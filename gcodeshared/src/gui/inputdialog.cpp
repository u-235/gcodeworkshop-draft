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

#include <QAbstractButton>  // for QAbstractButton
#include <QIcon>            // for QIcon
#include <QLabel>           // for QLabel
#include <QLineEdit>        // for QLineEdit
#include <QPalette>         // for QPalette
#include <QPushButton>      // for QPushButton
#include <QString>          // for QString
#include <Qt>               // for WindowFlags, Dialog

class QWidget;

#include <gui/inputdialog.h>

#include "ui_inputdialog.h"  // for Ui::InputDialog


GUI::InputDialog::InputDialog(QWidget* parent) :
	QDialog(parent, Qt::Dialog),
	ui(new Ui::InputDialog()),
	m_stopList(),
	m_caseSensetive(false),
	m_simplified(true)
{
	ui->setupUi(this);
	loadIcons();
	setModal(true);

	connect(ui->lineEdit, &QLineEdit::textChanged, this, &GUI::InputDialog::updateGuiState);
	connect(ui->btnAccept, &QAbstractButton::clicked, this, &GUI::InputDialog::accept);
	connect(ui->btnReject, &QAbstractButton::clicked, this, &GUI::InputDialog::reject);
}

GUI::InputDialog::InputDialog(const QString& title, QWidget* parent):
	InputDialog(parent)
{
	setWindowTitle(title);
}

GUI::InputDialog::~InputDialog()
{
	delete ui;
}

QString GUI::InputDialog::text() const
{
	if (m_simplified) {
		return ui->lineEdit->text().simplified();
	}

	return ui->lineEdit->text();
}

void GUI::InputDialog::setText(const QString& text)
{
	ui->lineEdit->setText(text);
	updateGuiState();
}

QStringList GUI::InputDialog::stopList() const
{
	return m_stopList;
}

void GUI::InputDialog::setStopList(const QStringList& list)
{
	m_stopList = list;
	updateGuiState();
}

QString GUI::InputDialog::label() const
{
	return ui->label->text();
}

void GUI::InputDialog::setLabel(const QString& text)
{
	ui->label->setText(text);
}

void GUI::InputDialog::setOptions(bool simplified, bool caseSensetive)
{
	m_simplified = simplified;
	m_caseSensetive = caseSensetive;
	updateGuiState();
}

bool GUI::InputDialog::isInputValid()
{
	QString text = ui->lineEdit->text();

	if (m_simplified) {
		text = text.simplified();
	}

	return !text.isEmpty() && !m_stopList.contains(text, m_caseSensetive ? Qt::CaseSensitive : Qt::CaseInsensitive);
}

void GUI::InputDialog::loadTranslations()
{
	ui->retranslateUi(this);
}

void GUI::InputDialog::loadIcons()
{
	ui->btnAccept->setIcon(QIcon(":/images/ok.png"));
	ui->btnReject->setIcon(QIcon(":/images/cansel.png"));
}

void GUI::InputDialog::updateGuiState()
{
	if (isInputValid()) {
		ui->lineEdit->setPalette(QPalette());
		ui->btnAccept->setEnabled(true);
	} else {
		QPalette palette;
		palette.setColor(ui->lineEdit->foregroundRole(), Qt::darkRed);
		ui->lineEdit->setPalette(palette);
		ui->btnAccept->setEnabled(false);
	}
}
