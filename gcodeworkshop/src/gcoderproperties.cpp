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

#include  <typeinfo>    // for bad_cast

#include <QSettings>        // for QSettings
#include <QString>          // for QString
#include <QVariant>         // for QVariant

#include <documentproperties.h> // for DocumentProperties
#include <gcoderproperties.h>   // IWYU pragma: associated

#include "gcoder.h"         // for DOCUMENT_TYPE
#include "highlightmode.h"  // for MODE_AUTO


#define CFG_SECTION  "GCoderProperties"

#define CFG_KEY_INTCAPSLOCK             "InternalCapsLock"
#define CFG_KEY_UNDERLINECHANGES        "UnderlineChanges"
#define CFG_KEY_WINDOWMODE              "WindowMode"
#define CFG_KEY_CLEARUNDOREDO           "ClearUndoRedoHistoty"
#define CFG_KEY_CLEARUNDERLINE          "ClearUnderlineHistoty"
#define CFG_KEY_EDITORTOOLTIPS          "EditorToolTips"
#define CFG_KEY_DEFAULTHIGHLIGHTMODE    "DefaultHighlightMode"
#define CFG_KEY_GUESSFILENAMEBYPROGNUM  "GuessFileNameByProgNum"
#define CFG_KEY_CHANGEDATEINCOMMENT     "ChangeDateInComment"
#define CFG_KEY_HIGHLIGHTON             "HighlightOn"
#define CFG_KEY_FONT_NAME               "FontName"
#define CFG_KEY_FONT_SIZE               "FontSize"
#define CFG_KEY_PRINTER_SPECIAL_STYLE   "PrinterSpecialStyle"
#define CFG_KEY_PRINTER_SPECIAL_FONT    "PrinterSpecialFont"
#define CFG_KEY_PRINTER_FONT_NAME       "PrinterFontName"
#define CFG_KEY_PRINTER_FONT_SIZE       "PrinterFontSize"


GCoderProperties::GCoderProperties()
{
	intCapsLock = true;
	underlineChanges = true;
	windowMode = SHOW_FILENAME | SHOW_FILEPATH | SHOW_PROGTITLE;
	clearUndoHistory = false;
	clearUnderlineHistory = false;
	editorToolTips = true;
	defaultHighlightMode = MODE_AUTO;
	guessFileNameByProgNum = true;
	changeDateInComment = false;
	syntaxH = true;
#ifdef Q_OS_WIN32
	fontName = "Courier New";
#else
	fontName = "Monospace";
#endif
	fontSize =  12;
	printerSpecialStyle = false;
	printerSpecialFont = false;
#ifdef Q_OS_WIN32
	printerFontName = "Courier New";
#else
	printerFontName = "Monospace";
#endif
	printerFontSize =  12;
}

GCoderProperties::GCoderProperties(const GCoderProperties& that) : DocumentProperties()
{
	GCoderProperties::operator=(that);
}

QString GCoderProperties::documentType() const
{
	return GCoder::DOCUMENT_TYPE;
}

DocumentProperties* GCoderProperties::clone() const
{
	GCoderProperties* prop = new GCoderProperties();
	prop->operator=(*this);
	return prop;
}

DocumentProperties& GCoderProperties::operator=(const DocumentProperties& that)
{
	try {
		const GCoderProperties& style = dynamic_cast<const GCoderProperties&>(that);
		return GCoderProperties::operator=(style);
	}  catch (std::bad_cast& e) {
	}

	return DocumentProperties::operator=(that);
}

GCoderProperties& GCoderProperties::operator=(const GCoderProperties& that)
{
	DocumentProperties::operator=(that);

	intCapsLock = that.intCapsLock;
	underlineChanges = that.underlineChanges;
	windowMode = that.windowMode;
	clearUndoHistory = that.clearUndoHistory;
	clearUnderlineHistory = that.clearUnderlineHistory;
	editorToolTips = that.editorToolTips;
	defaultHighlightMode = that.defaultHighlightMode;
	guessFileNameByProgNum = that.guessFileNameByProgNum;
	changeDateInComment = that.changeDateInComment;
	syntaxH = that.syntaxH;

	fontName = that.fontName;
	fontSize = that.fontSize;
	printerSpecialStyle = that.printerSpecialStyle;
	printerSpecialFont = that.printerSpecialFont;
	printerFontName = that.printerFontName;
	printerFontSize = that.printerFontSize;

	return *this;
}

bool GCoderProperties::operator==(const GCoderProperties& other) const
{
	if (intCapsLock == other.intCapsLock &&
	        underlineChanges == other.underlineChanges &&
	        windowMode == other.windowMode &&
	        clearUndoHistory == other.clearUndoHistory &&
	        clearUnderlineHistory == other.clearUnderlineHistory &&
	        editorToolTips == other.editorToolTips &&
	        defaultHighlightMode == other.defaultHighlightMode &&
	        guessFileNameByProgNum == other.guessFileNameByProgNum &&
	        changeDateInComment == other.changeDateInComment &&
	        syntaxH == other.syntaxH &&
	        fontName == other.fontName &&
	        fontSize == other.fontSize &&
	        printerSpecialStyle == other.printerSpecialStyle &&
	        printerSpecialFont == other.printerSpecialFont &&
	        printerFontName == other.printerFontName &&
	        printerFontSize == other.printerFontSize) {
		return true;
	} else {
		return false;
	}
}

bool GCoderProperties::operator!=(const GCoderProperties& other) const
{
	return !operator==(other);
}

void GCoderProperties::loadChild(QSettings* cfg)
{
	loadObsoleteSettings(cfg);

	cfg->beginGroup(CFG_SECTION);
	intCapsLock = cfg->value(CFG_KEY_INTCAPSLOCK, intCapsLock).toBool();
	underlineChanges = cfg->value(CFG_KEY_UNDERLINECHANGES, underlineChanges).toBool();
	windowMode = cfg->value(CFG_KEY_WINDOWMODE, windowMode).toInt();
	clearUndoHistory = cfg->value(CFG_KEY_CLEARUNDOREDO, clearUndoHistory).toBool();
	clearUnderlineHistory = cfg->value(CFG_KEY_CLEARUNDERLINE, clearUnderlineHistory).toBool();
	editorToolTips = cfg->value(CFG_KEY_EDITORTOOLTIPS, editorToolTips).toBool();
	defaultHighlightMode = cfg->value(CFG_KEY_DEFAULTHIGHLIGHTMODE, defaultHighlightMode).toInt();
	guessFileNameByProgNum = cfg->value(CFG_KEY_GUESSFILENAMEBYPROGNUM, guessFileNameByProgNum).toBool();
	changeDateInComment = cfg->value(CFG_KEY_CHANGEDATEINCOMMENT, changeDateInComment).toBool();
	syntaxH = cfg->value(CFG_KEY_HIGHLIGHTON, syntaxH).toBool();
	fontName = cfg->value(CFG_KEY_FONT_NAME, fontName).toString();
	fontSize = cfg->value(CFG_KEY_FONT_SIZE, fontSize).toInt();
	printerSpecialStyle = cfg->value(CFG_KEY_PRINTER_SPECIAL_STYLE, printerSpecialStyle).toBool();
	printerSpecialFont = cfg->value(CFG_KEY_PRINTER_SPECIAL_FONT, printerSpecialFont).toBool();
	printerFontName = cfg->value(CFG_KEY_PRINTER_FONT_NAME, printerFontName).toString();
	printerFontSize = cfg->value(CFG_KEY_PRINTER_FONT_SIZE, printerFontSize).toInt();
	cfg->endGroup();
}

void GCoderProperties::saveChild(QSettings* cfg) const
{
	removeObsoleteSettings(cfg);

	cfg->beginGroup(CFG_SECTION);
	cfg->setValue(CFG_KEY_INTCAPSLOCK, intCapsLock);
	cfg->setValue(CFG_KEY_UNDERLINECHANGES, underlineChanges);
	cfg->setValue(CFG_KEY_WINDOWMODE, windowMode);
	cfg->setValue(CFG_KEY_CLEARUNDOREDO, clearUndoHistory);
	cfg->setValue(CFG_KEY_CLEARUNDERLINE, clearUnderlineHistory);
	cfg->setValue(CFG_KEY_EDITORTOOLTIPS, editorToolTips);
	cfg->setValue(CFG_KEY_DEFAULTHIGHLIGHTMODE, defaultHighlightMode);
	cfg->setValue(CFG_KEY_GUESSFILENAMEBYPROGNUM, guessFileNameByProgNum);
	cfg->setValue(CFG_KEY_CHANGEDATEINCOMMENT, changeDateInComment);
	cfg->setValue(CFG_KEY_HIGHLIGHTON, syntaxH);
	cfg->setValue(CFG_KEY_FONT_NAME, fontName);
	cfg->setValue(CFG_KEY_FONT_SIZE, fontSize);
	cfg->setValue(CFG_KEY_PRINTER_SPECIAL_STYLE, printerSpecialStyle);
	cfg->setValue(CFG_KEY_PRINTER_SPECIAL_FONT, printerSpecialFont);
	cfg->setValue(CFG_KEY_PRINTER_FONT_NAME, printerFontName);
	cfg->setValue(CFG_KEY_PRINTER_FONT_SIZE, printerFontSize);
	cfg->endGroup();
}

void GCoderProperties::loadObsoleteSettings(QSettings* cfg)
{
	cfg->beginGroup("GCoderWidgetProperties");
	cfg->setValue(CFG_KEY_INTCAPSLOCK, intCapsLock);
	cfg->setValue(CFG_KEY_UNDERLINECHANGES, underlineChanges);
	cfg->setValue(CFG_KEY_WINDOWMODE, windowMode);
	cfg->setValue(CFG_KEY_CLEARUNDOREDO, clearUndoHistory);
	cfg->setValue(CFG_KEY_CLEARUNDERLINE, clearUnderlineHistory);
	cfg->setValue(CFG_KEY_EDITORTOOLTIPS, editorToolTips);
	cfg->setValue(CFG_KEY_DEFAULTHIGHLIGHTMODE, defaultHighlightMode);
	cfg->setValue(CFG_KEY_GUESSFILENAMEBYPROGNUM, guessFileNameByProgNum);
	cfg->setValue(CFG_KEY_CHANGEDATEINCOMMENT, changeDateInComment);
	cfg->setValue(CFG_KEY_HIGHLIGHTON, syntaxH);
	cfg->setValue(CFG_KEY_FONT_NAME, fontName);
	cfg->setValue(CFG_KEY_FONT_SIZE, fontSize);
	cfg->setValue(CFG_KEY_PRINTER_SPECIAL_STYLE, printerSpecialStyle);
	cfg->setValue(CFG_KEY_PRINTER_SPECIAL_FONT, printerSpecialFont);
	cfg->setValue(CFG_KEY_PRINTER_FONT_NAME, printerFontName);
	cfg->setValue(CFG_KEY_PRINTER_FONT_SIZE, printerFontSize);
	cfg->endGroup();
}

void GCoderProperties::removeObsoleteSettings(QSettings* cfg) const
{
	cfg->beginGroup("GCoderWidgetProperties");
	cfg->remove("");
	cfg->endGroup();
}
