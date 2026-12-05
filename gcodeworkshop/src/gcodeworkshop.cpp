/***************************************************************************
 *   Copyright (C) 2006-2018 by Artur Kozioł                               *
 *   artkoz78@gmail.com                                                    *
 *                                                                         *
 *   This file is part of GCodeWorkShop.                                   *
 *                                                                         *
 *   GCodeWorkShop is free software; you can redistribute it and/or modify *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

#include <QAbstractPrintDialog> // for QAbstractPrintDialog, QAbstractPrintDialog::PrintSelection
#include <QAction>              // for QAction
#include <QApplication>         // for QApplication, qApp
#include <QComboBox>            // for QComboBox, QComboBox::AdjustToContents
#include <QDesktopServices>     // for QDesktopServices
#include <QDialog>              // for QDialog, QDialog::Accepted
#include <QDir>                 // for QDir, operator|, QDir::Files, QDir::Hidden, QDir::Name, QDir::NoSymLinks
#include <QFile>                // for QFile
#include <QFileDialog>          // for QFileDialog, QFileDialog::DontConfirmOverwrite
#include <QFileInfo>            // for QFileInfo, QFileInfoList
#include <QFileSystemWatcher>   // for QFileSystemWatcher
#include <QIODevice>            // for QIODevice, QIODevice::ReadWrite, operator|, QIODevice::ReadOnly, QIODe...
#include <QList>                // for QList, QList<>::iterator, QList<>::const_iterator, QList<>::Iterator
#include <QMainWindow>          // for QMainWindow
#include <QMdiArea>             // for QMdiArea, QMdiArea::SubWindowView, QMdiArea::TabbedView
#include <QMdiSubWindow>        // for QMdiSubWindow
#include <QMenu>                // for QMenu
#include <QMessageBox>          // for QMessageBox, operator|, QMessageBox::Save, QMessageBox::Discard, QMess...
#include <QObject>              // for SIGNAL, SLOT, qobject_cast, emit
#include <QPageLayout>          // for QPageLayout, QPageLayout::Orientation
#include <QPageSize>            // for QPageSize, QPageSize::A4, QPageSize::PageSizeId
#include <QPoint>               // for QPoint
#include <QPrintDialog>         // for QPrintDialog
#include <QPrintPreviewDialog>  // for QPrintPreviewDialog
#include <QPrinter>             // for QPrinter, QPrinter::HighResolution, QPrinter::NativeFormat, QPrinter::...
#include <QProcess>             // for QProcess
#include <QRect>                // for QRect
#include <QSettings>            // for QSettings, QSettings::IniFormat, QSettings::NoError
#include <QStatusBar>           // for QStatusBar
#include <QString>              // for QString, operator+, operator!=, operator==
#include <QTextStream>          // for QTextStream
#include <QUrl>                 // for QUrl, QUrl::TolerantMode
#include <QVariant>             // for QVariant
#include <QWidget>              // for QWidget
#include <Qt>                   // for operator|, red, WindowStates, BusyCursor, Dialog, MouseFocusReason
#include <QtGlobal>             // for QFlags, QT_VERSION, QT_VERSION_CHECK, qMakeForeachContainer, Q_OS_LINUX

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	#include <QStringList>
#else
	using QStringList = QList<QString>;
#endif

#include <addons-actions.h>             // for Actions
#include <document.h>                   // for Document
#include <documentinfo.h>               // for DocumentInfo::Ptr, DocumentInfo
#include <documentmanager.h>            // for DocumentManager
#include <documentproperties.h>         // for DocumentProperties::Ptr, DocumentProperties
#include <documentstyle.h>              // for DocumentStyle::Ptr, DocumentStyle
#include <gcoderdocument.h>             // for GCoderDocument
#include <gcoderproperties.h>           // for GCoderProperties
#include <gcoderstyle.h>                // for GCoderStyle
#include <gcodeworkshop.h>              // IWYU pragma: associated
#include <kdiff3/common.h>              // getFilters()
#include <utils/as_const.h>
#include <utils/keysequencemap.h>       // for KeySequenceMap
#include <utils/medium.h>               // Medium
#include <utils/gcode-converter.h>      // for Converter
#include <version.h>

#include "gcoder.h"                         // for DOCUMENT_TYPE
#include "gcoderinfo.h"                     // for GCoderInfo
#include "gcoderproducer.h"                 // for GCoderProducer
#include "gcoderstylelist.h"                // for GCoderStyleList
#include "gcodeworkshoppriv.h"
#include "gui/workshop/defaultkeysequences.h"
#include "gui/workshop/editactions.h"       // for EditActions
#include "gui/workshop/fileactions.h"       // for FileActions
#include "gui/workshop/mainwindow.h"        // for MainWindow
#include "gui/workshop/toolactions.h"       // for ToolActions
#include "gui/newfile/newfiledialog.h"      // for newFileDialog
#include "gui/session/sessiondialog.h"      // for SessionDialog
#include "gui/setup/setupdialog.h"          // for AppConfig, SetupDialog
#include "highlightmode.h"                  // for MODE_AUTO, MODE_FANUC, MODE_HEIDENHAIN, MODE_HEIDENHAIN_ISO, MODE_LINU...
#include "recentfiles.h"                    // for RecentFiles
#include "sessionmanager.h"                 // for SessionManager
#include "tooltips.h"                       // for writeTooltipFile


#define EXAMPLES_PATH             "/usr/share/gcodeworkshop/EXAMPLES"

GCodeWorkShop* GCodeWorkShop::SINGLETON;

GCodeWorkShop* GCodeWorkShop::instance()
{
	if (SINGLETON == 0) {
		SINGLETON = new GCodeWorkShop(&Medium::instance());
	}

	return SINGLETON;
}

GCodeWorkShop::GCodeWorkShop(Medium* medium)
	: QObject(nullptr),
	  d(new GCodeWorkShopPriv(medium))
{
	d->setup(this);
	connect(d->recentFiles, &RecentFiles::saveRequest, this, &GCodeWorkShop::recentFilesChanged);

	d->shortcuts.insert(GUI::WorkShop::defaultKeySequence());
	connect(this, &GCodeWorkShop::loadSettings, [this](QSettings * cfg) {
		d->shortcuts.load(cfg);
		updateShortcuts(d->shortcuts);
	});
	connect(this, &GCodeWorkShop::saveSettings, [this](QSettings * cfg) {
		d->shortcuts.save(cfg);
	});

	d->documentManager->registerDocumentProducer(new GCoderProducer());
	connect(d->documentManager, &DocumentManager::closeRequested, this, &GCodeWorkShop::maybeSave,
	        Qt::ConnectionType::DirectConnection);
	connect(d->documentManager, &DocumentManager::customContextMenuRequested, this,
	        &GCodeWorkShop::customContextMenuRequest);
	connect(d->documentManager, &DocumentManager::fileWatchRequest, this, &GCodeWorkShop::watchFile);

	connect(d->sessionManager, &SessionManager::beforeCurrentSessionChanged, this,
	        &GCodeWorkShop::beforeCurrentSessionChanged);
	connect(d->sessionManager, &SessionManager::currentSessionChanged, this, &GCodeWorkShop::currentSessionChanged);
	connect(d->sessionManager, &SessionManager::saveRequest, this, &GCodeWorkShop::sessionsChanged);

	d->documentManager->setMdiArea(d->mainWindow->mdiArea());
	connect(d->recentFiles, &RecentFiles::fileListChanged, d->mainWindow,
	        &GUI::WorkShop::MainWindow::updateRecentFilesMenu);
	connect(d->documentManager, &DocumentManager::redoAvailable, d->mainWindow->editActions()->redo(),
	        &QAction::setEnabled);
	connect(d->documentManager, &DocumentManager::undoAvailable, d->mainWindow->editActions()->undo(),
	        &QAction::setEnabled);
	connect(d->documentManager, &DocumentManager::activeDocumentChanged, d->mainWindow,
	        &GUI::WorkShop::MainWindow::updateMenus);
	connect(d->documentManager, &DocumentManager::cursorPositionChanged, d->mainWindow,
	        &GUI::WorkShop::MainWindow::updateStatusBar);
	connect(d->documentManager, &DocumentManager::modificationChanged, d->mainWindow,
	        &GUI::WorkShop::MainWindow::updateMenus);
	connect(d->documentManager, &DocumentManager::selectionChanged, d->mainWindow, &GUI::WorkShop::MainWindow::updateMenus);
	connect(d->sessionManager, &SessionManager::sessionListChanged, d->mainWindow,
	        &GUI::WorkShop::MainWindow::updateSessionMenus);
	connect(this, &GCodeWorkShop::loadSettings, d->mainWindow, &GUI::WorkShop::MainWindow::loadSettings);
	connect(this, &GCodeWorkShop::saveSettings, d->mainWindow, &GUI::WorkShop::MainWindow::saveSettings);
	connect(this, &GCodeWorkShop::updateIcons, d->mainWindow, &GUI::WorkShop::MainWindow::loadIcons);
	connect(this, &GCodeWorkShop::updateTranslations, d->mainWindow, &GUI::WorkShop::MainWindow::loadTranslations);
}

GCodeWorkShop::~GCodeWorkShop()
{
	delete d;
}

void GCodeWorkShop::launch(const QStringList& args)
{
	d->loadSettings(Medium::instance().settings());
	emit loadSettings(Medium::instance().settings());

	bool diff = false;

	if (args.size() >= 3) {
		if (args.first() == "-diff") {
			diffTwoFiles(args.value(1), args.value(1));
			diff = true;
		}
	}

	if (!diff) {
		for (const QString& a : args) {
			openFile(a);
		}
	}

	if (!d->startEmpty) {
		openFilesFromSession();
	}

	d->mainWindow->fileActions()->openExample()->setEnabled(QDir(EXAMPLES_PATH).exists()
	        || QDir(QApplication::applicationDirPath() + "../" + "examples").exists()
	        || QDir(QApplication::applicationDirPath() + "../../" + "examples").exists());

	d->mainWindow->updateMenus();
	d->mainWindow->updateRecentFilesMenu(d->recentFiles->fileList());
	d->mainWindow->updateSessionMenus(d->sessionManager->sessionList());
	d->mainWindow->updateStatusBar();

	mainWindow()->show();
}

QMainWindow* GCodeWorkShop::mainWindow()
{
	return d->mainWindow;
}

DocumentManager* GCodeWorkShop::documentManager() const
{
	return d->documentManager;
}

QStringList GCodeWorkShop::fileFilter() const
{
	return d->extensions;
}

void GCodeWorkShop::setFileFilter(const QStringList& extensions)
{
	d->extensions = extensions;
	emit fileFilterChanged(d->extensions);
}

void GCodeWorkShop::closeCurrentWindow()
{
	d->mainWindow->mdiArea()->closeActiveSubWindow();
}

void GCodeWorkShop::closeAllMdiWindows()
{
	d->mainWindow->mdiArea()->closeAllSubWindows();
}

bool GCodeWorkShop::close()
{
	if (!d->mainWindow->maybeSave() || !maybeSaveAll()) {
		return false;
	}

	if (!d->startEmpty) {
		storeFileInfoInSession();
	}

	d->saveSettings(Medium::instance().settings());
	emit saveSettings(Medium::instance().settings());
	closeAllMdiWindows();
	return true;
}

Document* GCodeWorkShop::newFileFromTemplate()
{
	Document* doc = 0;

	GUI::NewFileDialog* newFileDlg = new GUI::NewFileDialog(mainWindow());
	newFileDlg->setNameFilters(d->extensions);
	newFileDlg->loadSettings(Medium::instance().settings());
	int result = newFileDlg->exec();

	if (result == QDialog::Accepted) {
		newFileDlg->saveSettings(Medium::instance().settings());
		const QString& fileName = newFileDlg->getChosenFile();
		doc = createDocument(GCoder::DOCUMENT_TYPE);

		if (!doc) {
			return nullptr;
		}

		if (!fileName.isEmpty() && !(fileName == tr("EMPTY FILE"))) {
			doc->loadTemplate(fileName);
		} else {
			doc->loadTemplate();
		}

		// TODO replace with DocumentProducer::createDocumentInfo
		DocumentInfo::Ptr info = DocumentInfo::Ptr(new GCoderInfo());
		doc->setDocumentInfo(info);
	}

	newFileDlg->deleteLater();
	return doc;
}

//**************************************************************************************************
//
//**************************************************************************************************

Document* GCodeWorkShop::newFile()
{
	Document* doc = createDocument(GCoder::DOCUMENT_TYPE);

	if (!doc) {
		return nullptr;
	}

	doc->loadTemplate();
	return doc;
}

//**************************************************************************************************
//
//**************************************************************************************************

void GCodeWorkShop::openDir(const QDir& dir)
{
	const QStringList& files = QFileDialog::getOpenFileNames(
	                               mainWindow(),
	                               tr("Select one or more files to open"),
	                               dir.canonicalPath(),
	                               getFilters(d->extensions), 0);

	for (const QString& fileName : files) {
		openFile(fileName);
	}
}

void GCodeWorkShop::open()
{
	openDir(currentPath());
	statusBarMessage(tr("File loaded"), 5000);
}

void GCodeWorkShop::openExample()
{
	QString dir;

	// TODO: change a path to the files
	if (QDir(EXAMPLES_PATH).exists()) {
		dir = EXAMPLES_PATH;
	} else {
		dir = QApplication::applicationDirPath() + "/" + "EXAMPLES";
	}

	openDir(dir);
	statusBarMessage(tr("File loaded"), 5000);
}

void GCodeWorkShop::openFile(const QString& fileName, const QString& mime)
{
	QFileInfo info(fileName);
	bool gcode = true;

	if (mime.isEmpty()) {
		gcode = d->extensions.contains("*." + info.suffix(), Qt::CaseInsensitive);
	} else {
		gcode = mime.contains("gcode");
	}

	if (gcode) {
		GCoderInfo* info = new GCoderInfo();
		info->filePath = fileName;
		info->readOnly = d->defaultReadOnly;
		info->highlightMode = defaultHighlightMode(QFileInfo(fileName).absolutePath());
		loadFile(DocumentInfo::Ptr(info), true);
	} else {
		QDesktopServices::openUrl(QUrl("file:///" + fileName, QUrl::TolerantMode));
	}
}

bool GCodeWorkShop::saveDocument(Document* doc, bool forceSaveAs)
{
	if (doc->isUntitled() || forceSaveAs) {
		QString oldFileName;

#ifdef Q_OS_LINUX
		QString extText = tr("CNC programs files %1 (%1);;");
#elif defined Q_OS_WIN32
		QString extText = tr("CNC programs files (%1);;");
#elif defined Q_OS_MACX
		QString extText = tr("CNC programs files %1 (%1);;");
#endif

		QString filters = extText.arg(d->saveExtension);

		for (const QString& ext : asConst(d->extensions)) {
			QString saveExt = extText.arg(ext);

			if (ext != d->saveExtension) {
				filters.append(saveExt);
			}
		}

		filters.append(tr("Text files (*.txt);;" "All files (*.* *)"));

		if (doc->isUntitled()) {
			oldFileName = doc->guessFileName();
		} else {
			oldFileName = doc->fileName();
		}

		if (QFileInfo(oldFileName).suffix() == "") {
			// sometimes when file has no extension QFileDialog::getSaveFileName will not apply chosen filter (extension)
			oldFileName.append(".nc");
		}

		QString newFileName = QFileDialog::getSaveFileName(
		                          mainWindow(),
		                          tr("Save file as..."),
		                          doc->dir().filePath(oldFileName),
		                          filters, nullptr, QFileDialog::DontConfirmOverwrite);

		if (newFileName.isEmpty() || newFileName.isNull()) {
			return false;
		}

		if (QFile::exists(newFileName)) {
			QMessageBox msgBox;
			msgBox.setParent(mainWindow(), Qt::Dialog);
			msgBox.setText(tr("<b>File \"%1\" exists.</b>").arg(newFileName));
			msgBox.setInformativeText(tr("Do you want overwrite it ?"));
			msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard);
			msgBox.setDefaultButton(QMessageBox::Discard);
			msgBox.setIcon(QMessageBox::Warning);

			if (msgBox.exec() != QMessageBox::Save) {
				return false;
			}
		}

		doc->setFilePath(newFileName);
	}

	QApplication::setOverrideCursor(Qt::WaitCursor);
	bool status = doc->save();
	QApplication::restoreOverrideCursor();
	return status;
}

bool GCodeWorkShop::save()
{
	Document* doc = activeDocument();

	if (!doc) {
		return true;
	}

	bool saved = saveDocument(doc, false);

	if (saved) {
		statusBarMessage(tr("File saved"), 5000);
	} else {
		QMessageBox::warning(mainWindow(), tr("GCodeWorkShop"), tr("Cannot write file \"%1\".\n %2")
		                     .arg(doc->filePath()).arg(doc->ioErrorString()));
	}

	return saved;
}

bool GCodeWorkShop::saveAll()
{
	bool saved = true;
	int i = 0;

	const auto dlist = d->documentManager->documentList();

	for (Document* doc : dlist) {
		if (doc->isModified()) {
			if (saveDocument(doc, false)) {
				i++;
			} else {
				saved = false;
				QMessageBox::warning(mainWindow(), tr("GCodeWorkShop"), tr("Cannot write file \"%1\".\n %2")
				                     .arg(doc->filePath()).arg(doc->ioErrorString()));
			}
		}
	}

	statusBarMessage(tr("Saved %1 files").arg(i), 5000);
	return saved;
}

bool GCodeWorkShop::saveAs()
{
	Document* doc = activeDocument();

	if (!doc) {
		return true;
	}

	bool saved = saveDocument(doc, true);

	if (saved) {
		statusBarMessage(tr("File saved"), 5000);
	} else {
		QMessageBox::warning(mainWindow(), tr("GCodeWorkShop"), tr("Cannot write file \"%1\".\n %2")
		                     .arg(doc->filePath()).arg(doc->ioErrorString()));
	}

	return saved;
}

bool GCodeWorkShop::maybeSaveAll()
{
	bool saved = true;

	const auto& dlist = d->documentManager->documentList();

	for (Document* doc : dlist) {
		if (!maybeSave(doc)) {
			saved = false;
		}
	}

	return saved;
}

bool GCodeWorkShop::maybeSave(Document* doc)
{
	if (doc->isModified()) {
		QMessageBox msgBox;
		msgBox.setParent(mainWindow(), Qt::Dialog);
		msgBox.setText(tr("<b>File: \"%1\"\n has been modified.</b>").arg(doc->filePath()));
		msgBox.setInformativeText(tr("Do you want to save your changes ?"));
		msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
		msgBox.setDefaultButton(QMessageBox::Save);
		msgBox.setIcon(QMessageBox::Warning);
		int ret = msgBox.exec();

		switch (ret) {
		case QMessageBox::Save:
			return saveDocument(doc, false);
			break;

		case QMessageBox::Discard:
			doc->setModified(false);
			return true;
			break;

		case QMessageBox::Cancel:
			return false;
			break;

		default:
			return true;
			break;
		}
	}

	return true;
}

void GCodeWorkShop::printFile()
{
#ifndef QT_NO_PRINTER

	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		QPrinter printer(QPrinter::HighResolution);
		loadPrinterSettings(&printer);

		printer.setOutputFormat(QPrinter::NativeFormat);

		QPrintDialog dialog(&printer, mainWindow());
		dialog.setWindowTitle(tr("Print Document"));

		if (gdoc->hasSelection()) {
			dialog.setOption(QAbstractPrintDialog::PrintSelection);
			printer.setPrintRange(QPrinter::Selection);
		}

		if (dialog.exec() == QDialog::Accepted) {
			printer.setDocName(gdoc->fileName());
			gdoc->print(&printer);
			statusBarMessage(tr("The document was sent to a printer %1...").arg(
			                     printer.printerName()), 5000);
			savePrinterSettings(&printer);
		}
	}

#endif
}

void GCodeWorkShop::filePrintPreview()
{
#ifndef QT_NO_PRINTER

	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		QPrinter printer(QPrinter::HighResolution);
		loadPrinterSettings(&printer);

		printer.setOutputFormat(QPrinter::NativeFormat);

		if (gdoc->hasSelection()) {
			printer.setPrintRange(QPrinter::Selection);
		}

		QPrintPreviewDialog preview(&printer, mainWindow());
		preview.setWindowFlags(Qt::Window);
		connect(&preview, &QPrintPreviewDialog::paintRequested, this, &GCodeWorkShop::printPreview);
		preview.exec();
		savePrinterSettings(&printer);
	}

#endif
}

void GCodeWorkShop::printPreview(QPrinter* printer)
{
#ifndef QT_NO_PRINTER

	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		printer->setDocName(gdoc->fileName());
		gdoc->print(printer);
		statusBarMessage(tr("The document was sent to a printer %1...").arg(
		                     printer->printerName()), 5000);
	}

#endif
}

void GCodeWorkShop::cut()
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		gdoc->cut();
	}
}

void GCodeWorkShop::copy()
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		gdoc->copy();
	}
}

void GCodeWorkShop::findInFl()
{
	d->mainWindow->findInFiles();
}

void GCodeWorkShop::selAll()
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		gdoc->selectAll();
	}
}

void GCodeWorkShop::config()
{
	AppConfig config;
	config.editorProperties = *d->documentManager->documentProperties(GCoder::DOCUMENT_TYPE);
	config.codeStyle = d->gcoderStyleList.style(d->gcoderStyleName);
	config.calcBinary = d->calcBinary;
	config.extensions = d->extensions;
	config.saveExtension = d->saveExtension;
	config.saveDirectory = d->saveDirectory;
	config.mdiTabbedMode = d->mainWindow->MdiTabbedMode();
	config.defaultReadOnly = d->defaultReadOnly;
	config.disableFileChangeMonitor = d->disableFileChangeMonitor;
	config.startEmpty = d->startEmpty;
	config.gcodeConverterOptions = GCode::Converter::defaultOptions();
	GUI::SetupDialog* setUpDialog = new GUI::SetupDialog(mainWindow(), &config);

	if (setUpDialog->exec() == QDialog::Accepted) {
		config = setUpDialog->getSettings();
		QSettings* cfg = Medium::instance().settings();
		d->documentManager->setDocumentProperties(DocumentProperties::Ptr(new GCoderProperties(
		            config.editorProperties)));
		config.editorProperties.save(cfg);
		emit intCapsLockChanged(config.editorProperties.intCapsLock);
		d->documentManager->setDocumentStyle(DocumentStyle::Ptr(new GCoderStyle(config.codeStyle)));

		if (!d->gcoderStyleList.setStyle(d->gcoderStyleName, config.codeStyle)) {
			d->gcoderStyleName = GCODER_USER_STYLE;
			d->gcoderStyleList.add(d->gcoderStyleName, config.codeStyle);
		}

		config.codeStyle.save(cfg);
		d->calcBinary = config.calcBinary;
		setFileFilter(config.extensions);
		d->saveExtension = config.saveExtension;
		d->saveDirectory = config.saveDirectory;
		d->mainWindow->setMdiTabbedMode(config.mdiTabbedMode);
		d->defaultReadOnly = config.defaultReadOnly;
		d->disableFileChangeMonitor = config.disableFileChangeMonitor;
		d->startEmpty = config.startEmpty;

		d->documentManager->updateDocuments(GCoder::DOCUMENT_TYPE);

		const auto& dlist = d->documentManager->documentList();

		for (Document* doc : dlist) {
			doc->setReadOnly(d->defaultReadOnly);
		}

		GCode::Converter::setDefaultOptions(config.gcodeConverterOptions);
	}

	delete setUpDialog;
}

void GCodeWorkShop::readOnly()
{
	if (activeDocument()) {
		activeDocument()->setReadOnly(d->mainWindow->editActions()->readOnly()->isChecked());
	}

	d->mainWindow->updateMenus();
}

void GCodeWorkShop::goToLine(const QString& fileName, int line)
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		QString childFileName = gdoc->filePath();
		childFileName = QDir().toNativeSeparators(childFileName);

		if (QDir().toNativeSeparators(fileName) != childFileName) {
			return;
		}

		gdoc->goToLine(line);
	}
}

void GCodeWorkShop::doDiffL()
{
	d->mainWindow->doDiffL();
}

void GCodeWorkShop::doDiffR()
{
	d->mainWindow->doDiffR();
}

void GCodeWorkShop::diffEditorFile()
{
	d->mainWindow->diffEditorFile();
}

void GCodeWorkShop::doDiff()
{
	d->mainWindow->doDiff();
}

void GCodeWorkShop::diffTwoFiles(const QString& filename1, const QString& filename2)
{
	d->mainWindow->diffTwoFiles(filename1, filename2);
}

void GCodeWorkShop::doCalc()
{
	if (!QFile::exists(d->calcBinary)) {
		QMessageBox::information(mainWindow(), tr("Information"),
		                         tr("Set correct calculator program name in configuration dialog."));
		return;
	}

	QProcess* proc = findChild<QProcess*>("Calc569");

	if (!proc) {
		proc = new QProcess(this);
		proc->setObjectName("Calc569");
	}

	bool isNotRun;
#if QT_VERSION < QT_VERSION_CHECK(5, 3, 0)
	isNotRun = proc->pid() == 0;
#else
	isNotRun = proc->processId() == 0;
#endif

	if (isNotRun) {
		proc->start(d->calcBinary, QStringList());
	}
}

void GCodeWorkShop::deleteText()
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		gdoc->removeSelectedText();
	}
}

void GCodeWorkShop::paste()
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		gdoc->paste();
	}
}

void GCodeWorkShop::undo()
{
	if (activeDocument()) {
		activeDocument()->undo();
	}
}

void GCodeWorkShop::redo()
{
	if (activeDocument()) {
		activeDocument()->redo();
	}
}

void GCodeWorkShop::activeWindowChanged(QMdiSubWindow* window)
{
	Q_UNUSED(window);
	Document* doc;

	if (d->documentManager->documentList().count() <= 1) {
		d->MdiWidgetsMaximized = true;
	}

	doc = activeDocument();

	if (doc) {
		d->MdiWidgetsMaximized = doc->widget()->parentWidget()->isMaximized();
		statusBarMessage(doc->filePath(), 9000);
	}

	d->mainWindow->updateCurrentSerialConfig();
	fireCurrentDirChanged();
}

void GCodeWorkShop::about()
{
	QMessageBox::about(mainWindow(), tr("About GCodeWorkShop"),
	                   tr("The <b>GCodeWorkShop</b> is text editor for CNC programmers."
	                      "<br>This is a fork of <a href='https://github.com/artur3/EdytorNC'>EdytorNC</a>."
	                      "<P>Version: %1"
	                      "<P>Copyright (C) 1998 - 2018 by <a href=\"mailto:artkoz78@gmail.com\">Artur Kozioł</a>"
	                      "<br>Copyright (C) 2020 - 2025 by <a href='mailto:nicegorov@yandex.ru'>Nick Egorrov</a>"
	                      "<h2>Sources and updates</h2>"
	                      "<p>Source code and new releases are available at the following addresses:"
	                      "<ul>"
	                      "<li><a href='https://github.com/GCodeProjects/GCodeWorkShop'>https://github.com/GCodeProjects/GCodeWorkShop</a></li>"
	                      "<li><a href='https://codeberg.org/u-235/GCodeWorkShop'>https://codeberg.org/u-235/GCodeWorkShop</a></li>"
	                      "<li><a href='https://gitflic.ru/project/u-235/gcodeworkshop'>https://gitflic.ru/project/u-235/gcodeworkshop</a></li>"
	                      "</ul>"
	                      "<h2>Thanks</h2>"
	                      "<P>Spanish translation, fixes and other help thanks to Otto Huamani"
	                      "<br />Catalan translation and deb package thanks to Jordi Sayol i Salomó"
	                      "<br />German translation and other fixes thanks to Michael Numberger"
	                      "<br />Czech translation thanks to Pavel Fric"
	                      "<br />Finnish translation thanks to Janne Mäntyharju"
	                      "<br />Dutch translation thanks to Henk van Andel"
	                      "<br />OS X patch and other updates thanks to Janne Mäntyharju"
	                      "<P>New EdytorNC icon thanks to Jakub Gajewski"
	                      "<P>GCodeWorkShop contains pieces of code from other Open Source projects."
	                      "<h2>License</h2>"
	                      "<P><i>GCodeWorkShop is free software; you can redistribute it and/or modify"
	                      "it under the terms of the GNU General Public License  as published by"
	                      "the Free Software Foundation; either version 2 of the License, or"
	                      "(at your option) any later version.</i>"
	                      "<P><i>The program is provided AS IS with NO WARRANTY OF ANY KIND,"
	                      "INCLUDING THE WARRANTY OF DESIGN,"
	                      "MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.</i>").arg(GCODEWORKSHOP_VERSION));
}

Document* GCodeWorkShop::createDocument(const QString& type)
{
	Document* doc = d->documentManager->createDocument(type, "");

	if (!doc) {
		return nullptr;
	}

	if (d->saveDirectory.isEmpty()) {
		doc->setPath(lastOpenedPath());
	} else {
		doc->setPath(d->saveDirectory);
	}

	if (d->MdiWidgetsMaximized) {
		doc->widget()->parentWidget()->showMaximized();
	} else {
		doc->widget()->parentWidget()->showNormal();
	}

	return doc;
}

Document* GCodeWorkShop::activeDocument() const
{
	return d->documentManager->activeDocument();
}

GCoderDocument* GCodeWorkShop::activeGCoderDocument() const
{
	return dynamic_cast<GCoderDocument*>(activeDocument());
}

Document* GCodeWorkShop::findDocument(const QString& fileName)
{
	QString canonicalFilePath = QFileInfo(fileName).canonicalFilePath();

	if (canonicalFilePath.isEmpty()) {
		canonicalFilePath = fileName;
	}

	return d->documentManager->findDocumentByFilePath(canonicalFilePath);
}

bool GCodeWorkShop::setActiveDocument(Document* doc)
{
	return d->documentManager->setActiveDocument(doc);
}

bool GCodeWorkShop::setActiveDocument(const QString& fileName)
{
	return d->documentManager->setActiveDocument(fileName);
}

QString GCodeWorkShop::currentPath() const
{
	Document* child = activeDocument();

	if (child) {
		return child->filePath();
	}

	return QDir::homePath();
}

QString GCodeWorkShop::lastOpenedPath() const
{
	return d->lastOpenedPath;
}

void GCodeWorkShop::setLastOpenedPath(const QString& path)
{
	d->lastOpenedPath = path;
}

void GCodeWorkShop::loadFile(const DocumentInfo::Ptr& info, bool checkAlreadyLoaded)
{
	QFileInfo file(info->filePath);

	if (!file.exists() || !file.isFile() || !file.isReadable()) {
		return;
	}

	info->filePath = file.canonicalFilePath();

	if (checkAlreadyLoaded && setActiveDocument(info->filePath)) {
		return;
	}

	Document* doc = createDocument(info->documentType());

	if (!doc) {
		return;
	}

	doc->setDocumentInfo(info);
	QApplication::setOverrideCursor(Qt::WaitCursor);
	bool status = doc->load();
	QApplication::restoreOverrideCursor();

	if (status) {
		setLastOpenedPath(file.path());
		d->mainWindow->updateStatusBar();
		d->recentFiles->add(info->filePath);
		fireCurrentDirChanged();
	} else {
		QMessageBox::warning(mainWindow(), tr("GCodeWorkShop"), tr("Cannot read file \"%1\".\n %2")
		                     .arg(doc->filePath()).arg(doc->ioErrorString()));
		doc->close();
	}
}

void GCodeWorkShop::recentFilesChanged()
{
	d->recentFiles->save(Medium::instance().settings());
}

void GCodeWorkShop::messReceived(const QString& text)
{
	QString str = text;
#if QT_VERSION < QT_VERSION_CHECK(5, 14, 0)
	auto behavior = QString::SkipEmptyParts;
#else
	auto behavior = Qt::SkipEmptyParts;
#endif
	QStringList list1 = str.split(";", behavior);

	for (int i = 0; i < list1.size(); ++i) {
		openFile(list1.at(i));
	}

	emit needToShow();
}

void GCodeWorkShop::showFindToolBar()
{
	d->mainWindow->showFindReplaceToolBar(false);
}

void GCodeWorkShop::showReplaceToolBar()
{
	d->mainWindow->showFindReplaceToolBar(true);
}

void GCodeWorkShop::createSerialToolBar()
{
	d->mainWindow->createSerialToolBar();
}

void GCodeWorkShop::attachSerialConfigToDir(const QString& name, bool attach)
{
	QFile file;

	bool hasMdiChild = (activeDocument() != 0);

	if (hasMdiChild) {
		QDir dir = activeDocument()->dir();
		dir.setFilter(QDir::Files | QDir::Hidden | QDir::NoSymLinks);
		dir.setSorting(QDir::Name);
		dir.setNameFilters(QStringList("*.ini"));

		const QFileInfoList& list = dir.entryInfoList();

		for (const QFileInfo& fileInfo : list) {
			file.setFileName(fileInfo.absoluteFilePath());
			file.remove();
		}

		if (attach) {
			file.setFileName(activeDocument()->path() + "/" + name + ".ini");
			file.open(QIODevice::ReadWrite);
			file.close();;
		}
	}
}

void GCodeWorkShop::createUserToolTipsFile()
{
	QString fileName;

	if (activeDocument()) {
		fileName = activeDocument()->path();
	} else {
		return;
	}

	fileName += "/cnc_tips.txt";

	if (QFileInfo(fileName).exists()) {
		openFile(fileName);
	} else {
		QFile file(fileName);

		if (!file.open(QIODevice::ReadWrite | QIODevice::Text)) {
			return;
		}

		// qDebug() << fileName;

		QTextStream out(&file);
		out << "# " << fileName << "\n" << "\n";
		out << "#+++++++++++++++++++++++++++++++++\n";
		out << tr("# ++++++ EXAMPLE ++++++") << "\n";
		out << "# [OKUMA]" << "\n";
		out << tr("# M00=\"<b>M00</b> - program stop, unconditional\"") << "\n";
		out << "#+++++++++++++++++++++++++++++++++\n\n";

		out << "[OKUMA]" << "\n" << "\n" << "\n";
		out << "[FANUC]" << "\n" << "\n" << "\n";
		out << "[SINUMERIK]" << "\n" << "\n" << "\n";
		out << "[SINUMERIK_840]" << "\n" << "\n" << "\n";
		out << "[PHILIPS]" << "\n" << "\n" << "\n";
		out << "[HEIDENHAIN]" << "\n" << "\n" << "\n";
		out << "[HEIDENHAIN_ISO]" << "\n" << "\n" << "\n";
		file.close();
		openFile(fileName);
	}

	setActiveDocument(fileName);
}

void GCodeWorkShop::createGlobalToolTipsFile()
{
	QString fileName = writeTooltipFile();


	if (QFileInfo(fileName).exists()) {
		openFile(fileName);
	}

	setActiveDocument(fileName);
}

void GCodeWorkShop::attachHighlighterToDir(bool attach)
{
	QFile file;

	bool hasMdiChild = (activeDocument() != 0);

	if (hasMdiChild) {
		QDir dir = activeDocument()->dir();
		dir.setFilter(QDir::Files | QDir::Hidden | QDir::NoSymLinks);
		dir.setSorting(QDir::Name);
		dir.setNameFilters(QStringList("*.cfg"));

		const QFileInfoList& list = dir.entryInfoList();

		for (const QFileInfo& fileInfo : list) {
			file.setFileName(fileInfo.absoluteFilePath());
			file.remove();
		}

		if (attach) {
			file.setFileName(activeDocument()->path() + "/" + d->mainWindow->highlightComboBox()->currentText() + ".cfg");
			file.open(QIODevice::ReadWrite);
			file.close();;
		}
	}
}

int GCodeWorkShop::defaultHighlightMode(const QString& filePath)
{
	QDir dir;
	bool ok;

	dir.setPath(filePath);
	dir.setFilter(QDir::Files | QDir::Hidden | QDir::NoSymLinks);
	dir.setSorting(QDir::Name);
	dir.setNameFilters(QStringList("*.cfg"));

	QFileInfoList list = dir.entryInfoList();

	if (!list.isEmpty()) {
		QFileInfo name = list.at(0);
		int id = d->mainWindow->highlightComboBox()->findText(name.baseName());

		if (id >= 0) {
			//highlightTypeCombo->setCurrentIndex(id);
			return (d->mainWindow->highlightComboBox()->itemData(id).toInt(&ok));
		}
	}

	return MODE_AUTO;
}

void GCodeWorkShop::fireCurrentDirChanged()
{
	QString path;

	if (d->mainWindow->isPanelHidden()) { //if((!isVisible()) || panelHidden)
		return;
	}

	if ((activeDocument() != nullptr) && !activeDocument()->isUntitled()) {
		path = activeDocument()->filePath();

		if (QFileInfo(path).exists()) {
			path = QFileInfo(path).canonicalPath();
		} else {
			path = path.remove(QFileInfo(path).fileName());
		}
	} else {
		path = lastOpenedPath();
	}

	if (path.isEmpty()) {
		return;
	}

	emit currentDirChanged(path);
}

void GCodeWorkShop::sessionsChanged()
{
	d->sessionManager->save(Medium::instance().settings());
}

void GCodeWorkShop::beforeCurrentSessionChanged()
{
	storeFileInfoInSession();
}

void GCodeWorkShop::currentSessionChanged()
{
	closeAllMdiWindows();
	openFilesFromSession();
	statusBarMessage(tr("Session %1 loaded").arg(d->sessionManager->currentSession()), 5000);
}

void GCodeWorkShop::changeSession(const QString& name)
{
	d->sessionManager->setCurrentSession(name);
}

void GCodeWorkShop::openFilesFromSession()
{
	const auto& dilist = d->sessionManager->documentInfoList();

	for (const DocumentInfo::Ptr& info : dilist) {
		d->MdiWidgetsMaximized = false;
		loadFile(info, false);
	}
}

void GCodeWorkShop::storeFileInfoInSession()
{
	QList<DocumentInfo::Ptr> infoList;
	const auto& dlist = d->documentManager->documentList();

	for (const Document* doc : dlist) {
		DocumentInfo::Ptr info = doc->documentInfo();
		infoList.append(info);
	}

	d->sessionManager->setDocumentInfoList(infoList);
}

void GCodeWorkShop::showSessionDialog()
{
	GUI::SessionDialog* sesDialog = new GUI::SessionDialog(mainWindow(), d->sessionManager);
	sesDialog->exec();
	sesDialog->deleteLater();
}

void GCodeWorkShop::savePrinterSettings(QPrinter* printer)
{
#ifndef QT_NO_PRINTER

	QSettings& settings = *Medium::instance().settings();

	settings.beginGroup("PrinterSettings");

	settings.setValue("PrinterName", printer->printerName());
	settings.setValue("CollateCopies", printer->collateCopies());
#if QT_VERSION < QT_VERSION_CHECK(5, 3, 0)
	settings.setValue("Orientation", printer->orientation());
#else
	settings.setValue("Orientation", printer->pageLayout().orientation());
#endif
	settings.setValue("ColorMode", printer->colorMode());
	QPageLayout layout = printer->pageLayout();
	settings.setValue("PageSize", layout.pageSize().id());
	settings.setValue("Duplex", printer->duplex());
	//settings.setValue("Resolution", printer->resolution());

	settings.endGroup();

#endif
}

void GCodeWorkShop::loadPrinterSettings(QPrinter* printer)
{
#ifndef QT_NO_PRINTER

	QSettings& settings = *Medium::instance().settings();

	settings.beginGroup("PrinterSettings");

	printer->setPrinterName(settings.value("PrinterName").toString());
	printer->setCollateCopies(settings.value("CollateCopies").toBool());
#if QT_VERSION < QT_VERSION_CHECK(5, 3, 0)
	printer->setOrientation((QPrinter::Orientation)settings.value("Orientation").toInt());
#else
	printer->pageLayout().setOrientation((QPageLayout::Orientation)
	                                     settings.value("Orientation").toInt());
#endif
	printer->setColorMode((QPrinter::ColorMode)settings.value("ColorMode").toInt());

	QPageLayout layout = printer->pageLayout();
	layout.setPageSize(QPageSize((QPageSize::PageSizeId)settings.value("PageSize",
	                             (int)QPageSize::A4).toInt()));
	printer->setPageLayout(layout);

	//printer->setPaperSize((QPrinter::PaperSize)settings.value("PageSize", (int)QPrinter::A4).toInt());
	printer->setDuplex((QPrinter::DuplexMode)settings.value("Duplex").toInt());
	//printer->setResolution(settings.value("Resolution").toInt());

	settings.endGroup();

#endif
}

void GCodeWorkShop::fileChanged(const QString& fileName)
{
	Document* doc = findDocument(fileName);
	bool modified = false;

	if (doc) {
		modified = doc->isModified();
		setActiveDocument(doc);
	} else {
		d->fileChangeMonitor->removePath(fileName);
		return;
	}

	d->fileChangeMonitor->addPath(fileName);

	QMessageBox msgBox;
	msgBox.setParent(mainWindow(), Qt::Dialog);
	msgBox.setText(tr("File \"%1\" <b>was modified on disk.</b><p>Do you want to reload it?</p>%2")
	               .arg(fileName)
	               .arg((modified ? tr("<p><b>Warning:</b> File in editor contains unsaved changes.</p>") : "")));
	msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
	msgBox.setDefaultButton(QMessageBox::No);
	msgBox.setIcon(QMessageBox::Warning);

	int ret = msgBox.exec();

	switch (ret) {
	case QMessageBox::Yes:
		QApplication::setOverrideCursor(Qt::WaitCursor);
		doc->load();
		QApplication::restoreOverrideCursor();
		break;

	case QMessageBox::No:
		break;

	default:
		break;
	}
}

void GCodeWorkShop::startSerialPortServer()
{
	QString path = QDir::toNativeSeparators(QApplication::applicationDirPath() + "/");
	QString fileName;

#ifdef Q_OS_WIN32
	fileName = "gcodefileserver.exe";
#else
	fileName = "gcodefileserver";
#endif

	QProcess::startDetached(path + fileName, QStringList(), path);
}

void GCodeWorkShop::tileSubWindowsHorizontally()
{
	d->mainWindow->mdiArea()->tileSubWindows();
}

void GCodeWorkShop::tileSubWindowsVertycally()
{
	if (d->mainWindow->mdiArea()->subWindowList().isEmpty()) {
		return;
	}

	QPoint position(0, 0);

	foreach (QMdiSubWindow* window, d->mainWindow->mdiArea()->subWindowList()) {
		QRect rect(0, 0, d->mainWindow->mdiArea()->width(),
		           d->mainWindow->mdiArea()->height() / d->mainWindow->mdiArea()->subWindowList().count());
		window->setGeometry(rect);
		window->move(position);
		position.setY(position.y() + window->height());
	}
}

void GCodeWorkShop::cascadeSubWindows()
{
	d->mainWindow->mdiArea()->cascadeSubWindows();
}

void GCodeWorkShop::activateNextSubWindow()
{
	d->mainWindow->mdiArea()->activateNextSubWindow();
}

void GCodeWorkShop::activatePreviousSubWindow()
{
	d->mainWindow->mdiArea()->activatePreviousSubWindow();
}

void GCodeWorkShop::customContextMenuRequest(Document* doc, const QPoint& pos)
{
	QMenu* menu = nullptr;

	if (!menu) {
		GCoderDocument* gdoc = dynamic_cast<GCoderDocument*>(doc);

		if (gdoc) {
			menu = doContextMenuGCoder(gdoc, pos);
		}
	}

	if (menu) {
		menu->exec(doc->widget()->mapToGlobal(pos));
		menu->deleteLater();
	}
}

QMenu* GCodeWorkShop::doContextMenuGCoder(GCoderDocument* doc, const QPoint& pos)
{
	QMenu* menu = doc->createStandardContextMenu(pos);
	menu->addSeparator();
	menu->addAction(d->mainWindow->addonsActions()->semiComment());
	menu->addAction(d->mainWindow->addonsActions()->paraComment());
	menu->addSeparator();
	menu->addAction(d->mainWindow->addonsActions()->blockSkipIncrement());
	menu->addAction(d->mainWindow->addonsActions()->blockSkipDecrement());
	menu->addAction(d->mainWindow->addonsActions()->blockSkipRemove());
	menu->addSeparator();
	menu->addAction(d->mainWindow->toolActions()->inLineCalc());
	return menu;
}

void GCodeWorkShop::doShowInLineCalc()
{
	GCoderDocument* gdoc = activeGCoderDocument();

	if (gdoc) {
		gdoc->showInLineCalc();
	}
}

void GCodeWorkShop::watchFile(const QString& fileName, bool add)
{
	if (!d->disableFileChangeMonitor) {
		bool exists = d->fileChangeMonitor->files().contains(fileName);

		if (add) {
			if (!exists) {
				d->fileChangeMonitor->addPath(fileName);
			}
		} else {
			if (exists) {
				d->fileChangeMonitor->removePath(fileName);
			}
		}
	}
}

void GCodeWorkShop::statusBarMessage(const QString& msg, int timeout)
{
	mainWindow()->statusBar()->showMessage(msg, timeout);
}
