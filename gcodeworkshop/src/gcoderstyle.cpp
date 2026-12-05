/*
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
#include <QtGlobal>         // for QT_VERSION, QT_VERSION_CHECK, Q_OS_LINUX

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	#include <QStringList>
#else
	#include <QList>
	using QStringList = QList<QString>;
#endif

#include <documentstyle.h>  // for DocumentStyle
#include <gcoderstyle.h>    // IWYU pragma: associated

#include "gcoder.h" // for DOCUMENT_TYPE


#define CFG_SECTION_GCODESTYLE  "GCoderStyle"
#define CFG_SECTION_COLOR       "Colors"

#define CFG_KEY_COLOR_LINE                  "Line"
#define CFG_KEY_COLOR_A                     "A"
#define CFG_KEY_COLOR_B                     "B"
#define CFG_KEY_COLOR_BACKGROUND            "Background"
#define CFG_KEY_COLOR_COMMENT               "Comment"
#define CFG_KEY_COLOR_DEFAULT               "Default"
#define CFG_KEY_COLOR_DHT                   "DHT"
#define CFG_KEY_COLOR_FS                    "FS"
#define CFG_KEY_COLOR_G                     "G"
#define CFG_KEY_COLOR_KEYWORD               "Keyword"
#define CFG_KEY_COLOR_L                     "L"
#define CFG_KEY_COLOR_M                     "M"
#define CFG_KEY_COLOR_MACRO                 "Macro"
#define CFG_KEY_COLOR_N                     "N"
#define CFG_KEY_COLOR_OPERATOR              "Operator"
#define CFG_KEY_COLOR_PROGNAME              "ProgName"
#define CFG_KEY_COLOR_R                     "R"
#define CFG_KEY_COLOR_SELECTION             "Selection"
#define CFG_KEY_COLOR_SELECTION_BACKGROUND  "SelectionBackground"
#define CFG_KEY_COLOR_UNDERLINE             "UnderLine"
#define CFG_KEY_COLOR_Z                     "Z"
#define CFG_KEY_USE_COLOR                   "UseColor"
#define CFG_KEY_USE_SELECTION               "UseSelection"


GCoderStyle::GCoderStyle()
{
	lineColor =  0xFEFFB6;
	underlineColor =  0x00FF00;
	overrideColorStyle = true;
	overrideSelectionStyle = false;
	selectionColor = 0xFFFFFF;
	selectionBackgroundColor = 0x308CC6;

	hColors.commentColor = 0xde0020;
	hColors.gColor = 0x1600ee;
	hColors.mColor = 0x80007d;
	hColors.nColor = 0x808080;
	hColors.lColor = 0x535b5f;
	hColors.fsColor = 0x516600;
	hColors.dhtColor = 0x660033;
	hColors.rColor = 0x24576f;
	hColors.macroColor = 0x000080;
	hColors.keyWordColor = 0x1d8000;
	hColors.progNameColor = 0x000000;
	hColors.operatorColor = 0x9a2200;
	hColors.zColor = 0x000080;
	hColors.aColor = 0x000000;
	hColors.bColor = 0x000000;
	hColors.defaultColor = 0x000000;
	hColors.backgroundColor = 0xFFFFFF;
}

GCoderStyle::GCoderStyle(const GCoderStyle& that) : DocumentStyle()
{
	GCoderStyle::operator=(that);
}

GCoderStyle GCoderStyle::classic()
{
	GCoderStyle style;
	return style;
}

GCoderStyle GCoderStyle::monochrome()
{
	GCoderStyle style;
	style.overrideColorStyle = true;
	style.overrideSelectionStyle = true;
	style.hColors.defaultColor = 0x000000;
	style.hColors.backgroundColor = 0xFFFFFF;
	style.selectionColor = 0xFFFFFF;
	style.selectionBackgroundColor = 0x000000;
	style.lineColor =  0xE0E0E0;
	style.underlineColor =  0x101010;

	style.hColors.commentColor = 0x000000;
	style.hColors.gColor = 0x000000;
	style.hColors.mColor = 0x000000;
	style.hColors.nColor = 0x000000;
	style.hColors.lColor = 0x000000;
	style.hColors.fsColor = 0x000000;
	style.hColors.dhtColor = 0x000000;
	style.hColors.rColor = 0x000000;
	style.hColors.macroColor = 0x000000;
	style.hColors.keyWordColor = 0x000000;
	style.hColors.progNameColor = 0x000000;
	style.hColors.operatorColor = 0x000000;
	style.hColors.zColor = 0x000000;
	style.hColors.aColor = 0x000000;
	style.hColors.bColor = 0x000000;
	return style;
}

GCoderStyle GCoderStyle::sea()
{
	GCoderStyle style;
	style.overrideColorStyle = true;
	style.overrideSelectionStyle = true;
	style.hColors.defaultColor = 0xFFFFFF;
	style.hColors.backgroundColor = 0x1D1972;
	style.selectionColor = 0x1D1972;
	style.selectionBackgroundColor = 0xFFFFFF;
	style.lineColor =  0x3D3846;
	style.underlineColor =  0x00FF00;

	style.hColors.commentColor = 0x77767B;
	style.hColors.gColor = 0xED333B;
	style.hColors.mColor = 0xF5C211;
	style.hColors.nColor = 0x00FF00;
	style.hColors.lColor = 0x00FF00;
	style.hColors.fsColor = 0xE5A50A;
	style.hColors.dhtColor = 0xF5C211;
	style.hColors.rColor = 0x00FF00;
	style.hColors.macroColor = 0xDEDDDA;
	style.hColors.keyWordColor = 0x00FF00;
	style.hColors.progNameColor = 0xFFFFFF;
	style.hColors.operatorColor = 0xFFFFFF;
	style.hColors.zColor = 0xFFFFFF;
	style.hColors.aColor = 0xFFFFFF;
	style.hColors.bColor = 0xFFFFFF;
	return style;
}

bool GCoderStyle::hasSettings(QSettings* cfg)
{
	return cfg->childGroups().contains(CFG_SECTION_GCODESTYLE);
}

void GCoderStyle::removeSettings(QSettings* cfg)
{
	cfg->beginGroup(CFG_SECTION_GCODESTYLE);
	cfg->remove("");
	cfg->endGroup();
}

QString GCoderStyle::documentType() const
{
	return GCoder::DOCUMENT_TYPE;
}

DocumentStyle* GCoderStyle::clone() const
{
	GCoderStyle* info = new GCoderStyle();
	info->operator=(*this);
	return info;
}

DocumentStyle& GCoderStyle::operator=(const DocumentStyle& that)
{
	try {
		const GCoderStyle& style = dynamic_cast<const GCoderStyle&>(that);
		return GCoderStyle::operator=(style);
	}  catch (std::bad_cast& e) {
	}

	return DocumentStyle::operator=(that);
}

bool GCoderStyle::operator==(const GCoderStyle& other) const
{
	if (lineColor == other.lineColor &&
	        underlineColor == other.underlineColor &&
	        overrideColorStyle == other.overrideColorStyle &&
	        overrideSelectionStyle == other.overrideSelectionStyle &&
	        selectionColor == other.selectionColor &&
	        selectionBackgroundColor == other.selectionBackgroundColor &&
	        hColors == other.hColors) {
		return true;
	} else {
		return false;
	}
}

bool GCoderStyle::operator!=(const GCoderStyle& other) const
{
	return !operator==(other);
}

GCoderStyle& GCoderStyle::operator=(const GCoderStyle& that)
{
	DocumentStyle::operator=(that);

	lineColor = that.lineColor;
	underlineColor = that.underlineColor;
	overrideColorStyle = that.overrideColorStyle;
	overrideSelectionStyle = that.overrideSelectionStyle;
	selectionColor = that.selectionColor;
	selectionBackgroundColor = that.selectionBackgroundColor;

	hColors = that.hColors;

	return *this;
}

void GCoderStyle::loadChild(QSettings* cfg)
{
	cfg->beginGroup(CFG_SECTION_GCODESTYLE);
	overrideColorStyle = cfg->value(CFG_KEY_USE_COLOR, overrideColorStyle).toBool();
	overrideSelectionStyle = cfg->value(CFG_KEY_USE_SELECTION, overrideSelectionStyle).toBool();

	cfg->beginGroup(CFG_SECTION_COLOR);
	lineColor = cfg->value(CFG_KEY_COLOR_LINE, lineColor).toInt();
	underlineColor = cfg->value(CFG_KEY_COLOR_UNDERLINE, underlineColor).toInt();
	selectionColor = cfg->value(CFG_KEY_COLOR_SELECTION, selectionColor).toInt();
	selectionBackgroundColor = cfg->value(CFG_KEY_COLOR_SELECTION_BACKGROUND, selectionBackgroundColor).toInt();

	hColors.commentColor = cfg->value(CFG_KEY_COLOR_COMMENT, hColors.commentColor).toInt();
	hColors.gColor = cfg->value(CFG_KEY_COLOR_G, hColors.gColor).toInt();
	hColors.mColor = cfg->value(CFG_KEY_COLOR_M, hColors.mColor).toInt();
	hColors.nColor = cfg->value(CFG_KEY_COLOR_N, hColors.nColor).toInt();
	hColors.lColor = cfg->value(CFG_KEY_COLOR_L, hColors.lColor).toInt();
	hColors.fsColor = cfg->value(CFG_KEY_COLOR_FS, hColors.fsColor).toInt();
	hColors.dhtColor = cfg->value(CFG_KEY_COLOR_DHT, hColors.dhtColor).toInt();
	hColors.rColor = cfg->value(CFG_KEY_COLOR_R, hColors.rColor).toInt();
	hColors.macroColor = cfg->value(CFG_KEY_COLOR_MACRO, hColors.macroColor).toInt();
	hColors.keyWordColor = cfg->value(CFG_KEY_COLOR_KEYWORD, hColors.keyWordColor).toInt();
	hColors.progNameColor = cfg->value(CFG_KEY_COLOR_PROGNAME, hColors.progNameColor).toInt();
	hColors.operatorColor = cfg->value(CFG_KEY_COLOR_OPERATOR, hColors.operatorColor).toInt();
	hColors.zColor = cfg->value(CFG_KEY_COLOR_Z, hColors.zColor).toInt();
	hColors.aColor = cfg->value(CFG_KEY_COLOR_A, hColors.aColor).toInt();
	hColors.bColor = cfg->value(CFG_KEY_COLOR_B, hColors.bColor).toInt();
	hColors.defaultColor = cfg->value(CFG_KEY_COLOR_DEFAULT, hColors.defaultColor).toInt();
	hColors.backgroundColor = cfg->value(CFG_KEY_COLOR_BACKGROUND, hColors.backgroundColor).toInt();
	cfg->endGroup();
	cfg->endGroup();
}

void GCoderStyle::saveChild(QSettings* cfg) const
{
	cfg->beginGroup(CFG_SECTION_GCODESTYLE);
	cfg->setValue(CFG_KEY_USE_COLOR, overrideColorStyle);
	cfg->setValue(CFG_KEY_USE_SELECTION, overrideSelectionStyle);

	cfg->beginGroup(CFG_SECTION_COLOR);
	cfg->setValue(CFG_KEY_COLOR_LINE, lineColor);
	cfg->setValue(CFG_KEY_COLOR_UNDERLINE, underlineColor);
	cfg->setValue(CFG_KEY_COLOR_SELECTION, selectionColor);
	cfg->setValue(CFG_KEY_COLOR_SELECTION_BACKGROUND, selectionBackgroundColor);

	cfg->setValue(CFG_KEY_COLOR_COMMENT, hColors.commentColor);
	cfg->setValue(CFG_KEY_COLOR_G, hColors.gColor);
	cfg->setValue(CFG_KEY_COLOR_M, hColors.mColor);
	cfg->setValue(CFG_KEY_COLOR_N, hColors.nColor);
	cfg->setValue(CFG_KEY_COLOR_L, hColors.lColor);
	cfg->setValue(CFG_KEY_COLOR_FS, hColors.fsColor);
	cfg->setValue(CFG_KEY_COLOR_DHT, hColors.dhtColor);
	cfg->setValue(CFG_KEY_COLOR_R, hColors.rColor);
	cfg->setValue(CFG_KEY_COLOR_MACRO, hColors.macroColor);
	cfg->setValue(CFG_KEY_COLOR_KEYWORD, hColors.keyWordColor);
	cfg->setValue(CFG_KEY_COLOR_PROGNAME, hColors.progNameColor);
	cfg->setValue(CFG_KEY_COLOR_OPERATOR, hColors.operatorColor);
	cfg->setValue(CFG_KEY_COLOR_B, hColors.bColor);
	cfg->setValue(CFG_KEY_COLOR_A, hColors.aColor);
	cfg->setValue(CFG_KEY_COLOR_Z, hColors.zColor);
	cfg->setValue(CFG_KEY_COLOR_DEFAULT, hColors.defaultColor);
	cfg->setValue(CFG_KEY_COLOR_BACKGROUND, hColors.backgroundColor);
	cfg->endGroup();
	cfg->endGroup();
}

void GCoderStyle::importFromV0(QSettings* cfg)
{
	lineColor = cfg->value("LineColor", lineColor).toInt();
	underlineColor = cfg->value("UnderlineColor", underlineColor).toInt();

	cfg->beginGroup("Highlight");
	hColors.commentColor = cfg->value("CommentColor", hColors.commentColor).toInt();
	hColors.gColor = cfg->value("GColor", hColors.gColor).toInt();
	hColors.mColor = cfg->value("MColor", hColors.mColor).toInt();
	hColors.nColor = cfg->value("NColor", hColors.nColor).toInt();
	hColors.lColor = cfg->value("LColor", hColors.lColor).toInt();
	hColors.fsColor = cfg->value("FsColor", hColors.fsColor).toInt();
	hColors.dhtColor = cfg->value("DhtColor", hColors.dhtColor).toInt();
	hColors.rColor = cfg->value("RColor", hColors.rColor).toInt();
	hColors.macroColor = cfg->value("MacroColor", hColors.macroColor).toInt();
	hColors.keyWordColor = cfg->value("KeyWordColor", hColors.keyWordColor).toInt();
	hColors.progNameColor = cfg->value("ProgNameColor", hColors.progNameColor).toInt();
	hColors.operatorColor = cfg->value("OperatorColor", hColors.operatorColor).toInt();
	hColors.zColor = cfg->value("ZColor", hColors.zColor).toInt();
	hColors.aColor = cfg->value("AColor", hColors.aColor).toInt();
	hColors.bColor = cfg->value("BColor", hColors.bColor).toInt();
	hColors.defaultColor = cfg->value("DefaultColor", hColors.defaultColor).toInt();
	hColors.backgroundColor = cfg->value("BackgroundColor", hColors.backgroundColor).toInt();
	cfg->endGroup();
}

HighlightColors::HighlightColors()
{
}

HighlightColors::HighlightColors(const HighlightColors& that)
{
	HighlightColors::operator=(that);
}

HighlightColors& HighlightColors::operator=(const HighlightColors& that)
{
	commentColor = that.commentColor;
	gColor = that.gColor;
	mColor = that.mColor;
	nColor = that.nColor;
	lColor = that.lColor;
	fsColor = that.fsColor;
	dhtColor = that.dhtColor;
	rColor = that.rColor;
	macroColor = that.macroColor;
	keyWordColor = that.keyWordColor;
	progNameColor = that.progNameColor;
	operatorColor = that.operatorColor;
	zColor = that.zColor;
	aColor = that.aColor;
	bColor = that.bColor;
	defaultColor = that.defaultColor;
	backgroundColor = that.backgroundColor;
	return *this;
}

bool HighlightColors::operator==(const HighlightColors& other) const
{
	if (
	    commentColor == other.commentColor &&
	    gColor == other.gColor &&
	    mColor == other.mColor &&
	    nColor == other.nColor &&
	    lColor == other.lColor &&
	    fsColor == other.fsColor &&
	    dhtColor == other.dhtColor &&
	    rColor == other.rColor &&
	    macroColor == other.macroColor &&
	    keyWordColor == other.keyWordColor &&
	    progNameColor == other.progNameColor &&
	    operatorColor == other.operatorColor &&
	    zColor == other.zColor &&
	    aColor == other.aColor &&
	    bColor == other.bColor &&
	    defaultColor == other.defaultColor &&
	    backgroundColor == other.backgroundColor) {
		return true;
	} else {
		return false;
	}
}

bool HighlightColors::operator!=(const HighlightColors& other) const
{
	return !HighlightColors::operator==(other);
}
