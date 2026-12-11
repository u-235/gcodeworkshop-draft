/*
 *  Copyright (C) 2006-2018 by Artur Kozioł, artkoz78@gmail.com
 *  Copyright (C) 2024 Nick Egorrov, nicegorov@yandex.ru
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

#ifndef GCODERPROPERTIES_H
#define GCODERPROPERTIES_H

#include <QString>  // for QString

class QSettings;

#include <documentproperties.h> // for DocumentProperties


enum WindowModeFlags {
	SHOW_FILENAME = 0x01,
	SHOW_FILEPATH = 0x02,
	SHOW_PROGTITLE = 0x04
};


class GCoderProperties: public DocumentProperties
{
public:
	GCoderProperties();
	GCoderProperties(const GCoderProperties& that);

	virtual QString documentType() const override;

	DocumentProperties* clone() const override;

	DocumentProperties& operator=(const DocumentProperties& that) override;
	virtual GCoderProperties& operator=(const GCoderProperties& that);

	bool operator==(const GCoderProperties& other) const;
	bool operator!=(const GCoderProperties& other) const;

	bool intCapsLock;
	bool syntaxH;
	bool underlineChanges;
	int windowMode;
	bool clearUndoHistory;
	bool clearUnderlineHistory;
	bool editorToolTips;
	int defaultHighlightMode;
	bool guessFileNameByProgNum;
	bool changeDateInComment;
	QString fontName;
	int fontSize;
	bool printerSpecialStyle; ///< For printing, use special GCoderStyle.
	bool printerSpecialFont; ///< For printing, use the #printerFontName and #printerFontSize.
	QString printerFontName;
	int printerFontSize;

protected:
	void loadChild(QSettings* cfg) override;
	void saveChild(QSettings* cfg) const override;
	void loadObsoleteSettings(QSettings* cfg);
	void removeObsoleteSettings(QSettings* cfg) const;
};

#endif // GCODERPROPERTIES_H
