/*
 *  Copyright (C) 2006-2018 by Artur Kozioł, artkoz78@gmail.com
 *  Copyright (C) 2026 Nick Egorrov, nicegorov@yandex.ru
 *
 *  This file is part of GCodeWorkShop.
 *
 *  GCodeWorkShop is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <QDir>                        // for QDir
#include <QFileSystemWatcher>          // for QFileSystemWatcher
#include <QObject>                     // for FunctionPointer<>::ArgumentCount, AreArgumentsCompatible<>::value, CheckCompatibleArguments<>::value, QObject
#include <QSettings>                   // for QSettings
#include <QString>                     // for QString
#include <QVariant>                    // for QVariant
#include <QtGlobal>                    // for QT_VERSION, QT_VERSION_CHECK, Q_OS_LINUX

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	#include <QStringList>
#else
	#include <QList>
	using QStringList = QList<QString>;
#endif

#include <documentmanager.h>            // for DocumentManager
#include <documentproperties.h>         // for DocumentProperties
#include <documentstyle.h>              // for DocumentStyle
#include <gcoderproperties.h>           // for GCoderProperties
#include <gcoderstyle.h>                // for GCoderStyle
#include <gcodeworkshop.h>              // for GCodeWorkShop
#include <utils/gcode-converter.h>      // for Converter

#include "gcoder.h"                     // for DOCUMENT_TYPE
#include "gui/workshop/mainwindow.h"    // for MainWindow
#include "recentfiles.h"                // for RecentFiles
#include "sessionmanager.h"             // for SessionManager

#include "gcodeworkshoppriv.h"

#define CFG_SECTION_GCODER              "GCoder"
#define CFG_SECTION_GCODER_CONVERTER    "Converter"

#define CFG_KEY_GCODER_STYLE        "Style"
#define CFG_KEY_GCODER_PRINT_STYLE  "PrintStyle"

#define CFG_KEY_CALC_BINARY                 "CalcBinary"
#define CFG_KEY_DEFAULT_SAVE_DIRECTORY      "DefaultSaveDirectory"
#define CFG_KEY_DEFAULT_SAVE_EXTENSION      "DefaultSaveExtension"
#define CFG_KEY_DISABLE_FILE_CHANGE_MONITOR "DisableFileChangeMonitor"
#define CFG_KEY_EXTENSIONS                  "Extensions"
#define CFG_KEY_LAST_DIR                    "LastDir"
#define CFG_KEY_START_EMPTY                 "StartEmpty"
#define CFG_KEY_VIEWER_MODE                 "ViewerMode"


GCodeWorkShopPriv::GCodeWorkShopPriv(Medium* m) :
	medium(m),
	shortcuts(),
	calcBinary(),
	extensions(QStringList{"*.nc", "*.cnc"}),
	saveExtension(QString("*.nc")),
	saveDirectory(QDir::homePath()),
	lastOpenedPath(),
	MdiWidgetsMaximized(true),
	defaultReadOnly(false),
	startEmpty(false),
	disableFileChangeMonitor(false),
	findInFilesHighlightEnable(true),
	gcoderStyleName("Classic"),
	gcoderPrintStyleName("Monochrome"),
	gcoderStyleList(),
	documentManager(nullptr),
	sessionManager(nullptr),
	recentFiles(nullptr),
	mainWindow(nullptr),
	fileChangeMonitor(nullptr)
{
#ifdef Q_OS_LINUX
	calcBinary = "kcalc";
#endif

#ifdef Q_OS_WIN32
	calcBinary = "calc.exe";
#endif

	gcoderStyleList.add("Classic", GCoderStyle::classic(), true);
	gcoderStyleList.add("Monochrome", GCoderStyle::monochrome(), true);
	gcoderStyleList.add("Sea", GCoderStyle::sea(), true);
}

GCodeWorkShopPriv::~GCodeWorkShopPriv()
{
}

void GCodeWorkShopPriv::setup(GCodeWorkShop* app)
{
	this->app = app;
	documentManager = new DocumentManager(app);
	sessionManager = new SessionManager(documentManager, app);
	recentFiles = new RecentFiles(app);
	mainWindow = new GUI::WorkShop::MainWindow(app);
	fileChangeMonitor = new QFileSystemWatcher(app);
	QObject::connect(fileChangeMonitor, &QFileSystemWatcher::fileChanged, app, &GCodeWorkShop::fileChanged);
}

void GCodeWorkShopPriv::loadSettings(QSettings* cfg)
{
	loadObsoleteSettings(cfg);

	lastOpenedPath = cfg->value(CFG_KEY_LAST_DIR,  lastOpenedPath).toString();
	app->setFileFilter(cfg->value(CFG_KEY_EXTENSIONS, extensions).toStringList());
	saveExtension = cfg->value(CFG_KEY_DEFAULT_SAVE_EXTENSION, saveExtension).toString();
	saveDirectory = cfg->value(CFG_KEY_DEFAULT_SAVE_DIRECTORY, saveDirectory).toString();
	calcBinary = cfg->value(CFG_KEY_CALC_BINARY, calcBinary).toString();
	defaultReadOnly = cfg->value(CFG_KEY_VIEWER_MODE, defaultReadOnly).toBool();
	startEmpty = cfg->value(CFG_KEY_START_EMPTY, startEmpty).toBool();
	disableFileChangeMonitor = cfg->value(CFG_KEY_DISABLE_FILE_CHANGE_MONITOR, disableFileChangeMonitor).toBool();

	cfg->beginGroup(CFG_SECTION_GCODER);
	gcoderStyleName = cfg->value(CFG_KEY_GCODER_STYLE, gcoderStyleName).toString();
	gcoderPrintStyleName = cfg->value(CFG_KEY_GCODER_PRINT_STYLE, gcoderPrintStyleName).toString();
	cfg->beginGroup(CFG_SECTION_GCODER_CONVERTER);
	GCode::Converter::Options gcodeOptions = GCode::Converter::defaultOptions();
	gcodeOptions.load(cfg);
	GCode::Converter::setDefaultOptions(gcodeOptions);
	cfg->endGroup();
	cfg->endGroup();

	GCoderProperties::Ptr prop = documentManager->documentProperties(GCoder::DOCUMENT_TYPE);

	if (prop) {
		prop->load(cfg);
		documentManager->setDocumentProperties(prop);
	}

	gcoderStyleList.load(cfg);
	documentManager->setDocumentStyle(DocumentStyle::Ptr(gcoderStyleList.style(gcoderStyleName).clone()));

	recentFiles->load(cfg);
	sessionManager->load(cfg);
}

void GCodeWorkShopPriv::saveSettings(QSettings* cfg) const
{
	removeObsoleteSettings(cfg);

	cfg->setValue(CFG_KEY_LAST_DIR, lastOpenedPath);
	cfg->setValue(CFG_KEY_EXTENSIONS, extensions);
	cfg->setValue(CFG_KEY_DEFAULT_SAVE_EXTENSION, saveExtension);
	cfg->setValue(CFG_KEY_DEFAULT_SAVE_DIRECTORY, saveDirectory);
	cfg->setValue(CFG_KEY_CALC_BINARY, calcBinary);
	cfg->setValue(CFG_KEY_VIEWER_MODE, defaultReadOnly);
	cfg->setValue(CFG_KEY_START_EMPTY, startEmpty);
	cfg->setValue(CFG_KEY_DISABLE_FILE_CHANGE_MONITOR, disableFileChangeMonitor);

	cfg->beginGroup(CFG_SECTION_GCODER);
	cfg->setValue(CFG_KEY_GCODER_STYLE, gcoderStyleName);
	cfg->setValue(CFG_KEY_GCODER_PRINT_STYLE, gcoderPrintStyleName);
	cfg->beginGroup(CFG_SECTION_GCODER_CONVERTER);
	GCode::Converter::defaultOptions().save(cfg);
	cfg->endGroup();
	cfg->endGroup();

	gcoderStyleList.save(cfg);
}

void GCodeWorkShopPriv::loadObsoleteSettings(QSettings* cfg)
{
	cfg->beginGroup("GCode");
	cfg->beginGroup("Converter");
	GCode::Converter::Options gcodeOptions = GCode::Converter::defaultOptions();
	gcodeOptions.load(cfg);
	GCode::Converter::setDefaultOptions(gcodeOptions);
	cfg->endGroup();
	cfg->endGroup();

	if (GCoderStyle::hasSettings(cfg)) {
		GCoderStyle st{};
		st.load(cfg);

		if (gcoderStyleList.add(GCODER_USER_STYLE, st)) {
			gcoderStyleName = GCODER_USER_STYLE;
		}
	}
}

void GCodeWorkShopPriv::removeObsoleteSettings(QSettings* cfg) const
{
	cfg->remove("LastDoc");
	cfg->remove("FileDialogState");
	cfg->remove("FindIgnoreComments");
	cfg->remove("FindWholeWords");
	cfg->remove("SerialToolbarShown");
	cfg->remove("TemplatePath");
	cfg->beginGroup("GCode");
	cfg->remove("");
	cfg->endGroup();

	GCoderStyle::removeSettings(cfg);
}
