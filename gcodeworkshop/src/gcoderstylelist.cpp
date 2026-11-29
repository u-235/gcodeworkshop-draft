/*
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

#include <QSettings> // for QSettings
#include <QVariant>  // for QVariant

#include "gcoderstylelist.h"

#define CFG_SECTION                 "GCoderStyleList"
#define CFG_KEY_ITEM_NAME           "Name"


GCoderStyleList::GCoderStyleList():
	m_styles()
{
}

int GCoderStyleList::size() const
{
	return m_styles.size();
}

int GCoderStyleList::indexOf(const QString& name) const
{
	for (int i = 0; i < m_styles.size(); ++i) {
		if (m_styles[i].name == name) {
			return i;
		}
	}

	return -1;
}

int GCoderStyleList::indexOf(const GCoderStyle& style) const
{
	for (int i = 0; i < m_styles.size(); ++i) {
		if (m_styles[i].style == style) {
			return i;
		}
	}

	return -1;
}

bool GCoderStyleList::contains(const QString& name) const
{
	return indexOf(name) >= 0;
}

bool GCoderStyleList::contains(const GCoderStyle& style) const
{
	return indexOf(style) >= 0;
}

bool GCoderStyleList::isReadOnly(int ind) const
{
	return ind < 0 || ind >= m_styles.size() || m_styles[ind].readOnly;
}

bool GCoderStyleList::isReadOnly(const QString& name) const
{
	return isReadOnly(indexOf(name));
}

QString GCoderStyleList::name(int ind) const
{
	if (ind < 0 || ind >= m_styles.size()) {
		return QString();
	}

	return m_styles[ind].name;
}

GCoderStyle GCoderStyleList::style(int ind) const
{
	if (ind < 0 || ind >= m_styles.size()) {
		return GCoderStyle();
	}

	return m_styles[ind].style;
}

GCoderStyle GCoderStyleList::style(const QString& name) const
{
	return style(indexOf(name));
}

bool GCoderStyleList::setStyle(int ind, const GCoderStyle& style)
{
	if (ind < 0 || ind >= m_styles.size() || m_styles[ind].readOnly) {
		return false;
	}

	m_styles[ind].style = style;
	return true;
}

bool GCoderStyleList::setStyle(const QString& name, const GCoderStyle& style)
{
	return setStyle(indexOf(name), style);
}

bool GCoderStyleList::add(const QString& name, const GCoderStyle& style, bool readOnly)
{
	if (name.isEmpty() || contains(name)) {
		return false;
	}

	m_styles.append({name, style, readOnly});
	return true;
}

bool GCoderStyleList::rename(const QString& before, const QString& after)
{
	int ind = indexOf(before);

	if (isReadOnly(ind)) {
		return false;
	}

	m_styles[ind].name = after;
	return true;
}

bool GCoderStyleList::remove(int ind)
{
	if (ind < 0 || ind >= m_styles.size()) {
		return false;
	}

	m_styles.removeAt(ind);
	return true;
}

bool GCoderStyleList::remove(const QString& name)
{
	return remove(indexOf(name));
}

QStringList GCoderStyleList::names() const
{
	QStringList n;

	for (auto i : m_styles) {
		n.append(i.name);
	}

	return n;
}

QList<GCoderStyleList::NamedStyle> GCoderStyleList::styles() const
{
	return m_styles;
}

void GCoderStyleList::load(QSettings* cfg)
{
	cfg->beginGroup(CFG_SECTION);

	for (int i = 1; true; i++) {
		cfg->beginGroup(QString::number(i));

		if (!cfg->contains(CFG_KEY_ITEM_NAME)) {
			cfg->endGroup();
			break;
		}

		QString name = cfg->value(CFG_KEY_ITEM_NAME, "NO NAME").toString();
		GCoderStyle style;
		style.load(cfg);
		add(name, style);
		cfg->endGroup(); // Number i
	}

	cfg->endGroup();
}

void GCoderStyleList::save(QSettings* cfg) const
{
	cfg->beginGroup(CFG_SECTION);
	cfg->remove("");
	int styleCount = 0;

	for (const auto& item : m_styles) {
		if (item.readOnly) {
			continue;
		}

		cfg->beginGroup(QString::number(++styleCount));
		cfg->setValue(CFG_KEY_ITEM_NAME, item.name);
		item.style.save(cfg);
		cfg->endGroup();
	}

	cfg->endGroup();
}
