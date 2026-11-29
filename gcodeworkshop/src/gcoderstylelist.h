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

#ifndef GCODERSTYLELIST_H
#define GCODERSTYLELIST_H

#include <QList>
#include <QString>
#include <QtGlobal> // QT_VERSION, QT_VERSION_CHECK

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	#include <QStringList>
#else
	using QStringList = QList<QString>;
#endif

class QSettings;

#include "gcoderstyle.h"


class GCoderStyleList
{
public:
	GCoderStyleList();

	int size() const;
	int indexOf(const QString& name) const;
	int indexOf(const GCoderStyle& style) const;
	bool contains(const QString& name) const;
	bool contains(const GCoderStyle& style) const;
	bool isReadOnly(int ind) const;
	bool isReadOnly(const QString& name) const;
	QString name(int ind) const;
	GCoderStyle style(int ind) const;
	GCoderStyle style(const QString& name) const;
	bool setStyle(int ind, const GCoderStyle& style);
	bool setStyle(const QString& name, const GCoderStyle& style);

	bool add(const QString& name, const GCoderStyle& style, bool readOnly = false);
	bool rename(const QString& before, const QString& after);
	bool remove(int ind);
	bool remove(const QString& name);

	struct NamedStyle {
		QString name;
		GCoderStyle style;
		bool readOnly;
	};

	QList<NamedStyle> styles() const;
	QStringList names() const;

	void load(QSettings* cfg);
	void save(QSettings* cfg) const;

private:
	QList<NamedStyle> m_styles;
};

#endif // GCODERSTYLELIST_H
