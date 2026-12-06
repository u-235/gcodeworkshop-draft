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

#ifndef GUI_NAMEDIALOG_H
#define GUI_NAMEDIALOG_H

#include <QDialog>  // for QDialog
#include <QObject>  // for Q_OBJECT, slots
#include <QString>  // for QString
#include <QtGlobal> // QT_VERSION, QT_VERSION_CHECK

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	#include <QStringList>
#else
	#include <QList>
	using QStringList = QList<QString>;
#endif

class QWidget;

namespace Ui {
class InputDialog;
}


namespace GUI {
/**
 * @brief InputDialog receives and validates user input.
 *
 * The text entered by the user is checked for validity, and the "OK" button is
 * enabled only when the input is valid. The validation process is as follows:
 * 1. Leading and trailing whitespace is removed from the entered text.
 * 2. The cleaned input is compared against a "stop list", with the comparison
 *    being case-insensitive.
 * 3. If no matches are found, the input is considered valid.
 *
 * The stop list is defined using the setStopList() function, and comparison
 * options can be adjusted via the setOptions() function.
 *
 * The initial value of the input field can be set using the setText() function,
 * and the current value can be retrieved using the text() function. Note that
 * the text() function may strip leading and trailing whitespace from the input.
 */
class InputDialog: public QDialog
{
	Q_OBJECT

public:
	/// Creates a new dialog.
	explicit InputDialog(QWidget* parent = nullptr);

	/// Creates a new dialog and sets the title.
	explicit InputDialog(const QString& title, QWidget* parent = nullptr);

	~InputDialog();

	/**
	 * @brief Returns the text entered by the user.
	 *
	 * By default, leading and trailing whitespace is removed from the text.
	 * This behavior can be modified using the setOptions() function.
	 *
	 * @see isInputValid()
	 */
	QString text() const;

	/// Sets the initial text for the input field.
	void setText(const QString& text);

	/**
	 * @brief Returns the stop list.
	 *
	 * @see setStopList()
	 */
	QStringList stopList() const;

	/**
	 * @brief Sets the stop list.
	 *
	 * The dialog does not modify the specified stop list. By default,
	 * the stop list is empty.
	 *
	 * @see stopList()
	 */
	void setStopList(const QStringList& list);

	/**
	 * @brief Returns the text of the label above the input field.
	 *
	 * @see setLabel()
	 */
	QString label() const;

	/**
	 * @brief Sets the text of the label above the input field.
	 *
	 * @see label()
	 */
	void setLabel(const QString& text);

	/**
	 * @brief Sets validation options for user input.
	 *
	 * @param simplified    If set to @c true, a copy of the user input is
	 *    stripped of leading and trailing whitespace before comparison. This
	 *    setting also affects the cleaning of the value returned by the text()
	 *    function. By default, the corresponding internal variable is set to
	 *    @c true.
	 * @param caseSensetive Specifies how user input is compared against a stop
	 *    list. If set to @c true, the comparison is case-sensitive. By default,
	 *    the corresponding internal variable is set to @c false.
	 *
	 * @see isInputValid()
	 * @see text()
	 */
	void setOptions(bool simplified, bool caseSensetive);

	/**
	 * @brief Checks if user input is valid.
	 *
	 * @see setOptions
	 * @see text()
	 */
	bool isInputValid();

public slots:
	void loadTranslations();
	void loadIcons();

protected slots:
	void updateGuiState();

private:
	Ui::InputDialog* ui;
	QStringList m_stopList;
	bool m_caseSensetive;
	bool m_simplified;
};
} // namespace GUI

#endif // GUI_NAMEDIALOG_H
