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

#ifndef DOCUMENTPRODUCER_H
#define DOCUMENTPRODUCER_H

class QString;

#include <documentproperties.h> // for DocumentProperties, DocumentProperties::Ptr
#include <documentstyle.h>      // for DocumentStyle, DocumentStyle::Ptr

class Document;
class DocumentInfo;


class DocumentProducer
{
public:
	DocumentProducer(DocumentStyle* style, DocumentStyle* printerStyle, DocumentProperties* properties);
	virtual ~DocumentProducer();

	virtual QString documentType() const = 0;
	virtual QString brief() const = 0;

	virtual DocumentStyle::Ptr documentStyle() const;
	virtual bool setDocumentStyle(const DocumentStyle::Ptr& style);

	virtual DocumentProperties::Ptr documentProperties() const;
	virtual bool setDocumentProperties(const DocumentProperties::Ptr& properties);

	DocumentStyle::Ptr printerStyle() const;
	bool setPrinterStyle(const DocumentStyle::Ptr& style);

	virtual void updateDocument(Document* document);

	virtual Document* createDocument() const = 0;
	virtual DocumentInfo* createDocumentInfo() = 0;
	virtual DocumentStyle* createDocumentStyle() = 0;
	virtual DocumentProperties* createDocumentProperties() = 0;

protected:
	DocumentStyle::Ptr m_documentStyle;
	DocumentStyle::Ptr m_printerStyle;
	DocumentProperties::Ptr m_documentProperties;
};

#endif // DOCUMENTPRODUCER_H
