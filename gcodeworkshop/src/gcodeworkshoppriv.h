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

#ifndef GCODEWORKSHOPPRIV_H
#define GCODEWORKSHOPPRIV_H

#include <QString>      // for QString
#include <QtGlobal>     // QT_VERSION, QT_VERSION_CHECK

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	#include <QStringList>
#else
	#include <QList>
	using QStringList = QList<QString>;
#endif

class QFileSystemWatcher;
class QSettings;

#include <utils/keysequencemap.h>   // for KeySequenceMap

#include "gcoderstylelist.h"

#define GCODER_USER_STYLE   "User style"

class DocumentManager;
class GCodeWorkShop;
class Medium;
class RecentFiles;
class SessionManager;

namespace GUI {
namespace WorkShop {
class MainWindow;
} // namespace WorkShop
} // namespace GUI

class GCodeWorkShopPriv
{
public:
	GCodeWorkShopPriv(Medium* m);
	~GCodeWorkShopPriv();

	void setup(GCodeWorkShop* app);

	void loadSettings(QSettings* cfg);
	void saveSettings(QSettings* cfg) const;
	void loadObsoleteSettings(QSettings* cfg);
	void removeObsoleteSettings(QSettings* cfg) const;

public:
	Medium* const medium;
	KeySequenceMap shortcuts;
	QString calcBinary;
	QStringList extensions;
	QString saveExtension;
	QString saveDirectory;
	QString lastOpenedPath;
	bool MdiWidgetsMaximized;
	bool defaultReadOnly;
	bool startEmpty;
	bool disableFileChangeMonitor;
	bool findInFilesHighlightEnable;
	QString gcoderStyleName;
	QString gcoderPrintStyleName;
	GCoderStyleList gcoderStyleList;

	DocumentManager* documentManager;
	SessionManager* sessionManager;
	RecentFiles* recentFiles;
	GUI::WorkShop::MainWindow* mainWindow;
	QFileSystemWatcher* fileChangeMonitor;

private:
	GCodeWorkShop* app;
};

#endif // GCODEWORKSHOPPRIV_H
