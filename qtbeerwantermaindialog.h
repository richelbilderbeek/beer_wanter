//---------------------------------------------------------------------------
/*
BeerWanter. A simple game.
Copyright (C) 2005-2016 Richel Bilderbeek

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.If not, see <http://www.gnu.org/licenses/>.
*/
//---------------------------------------------------------------------------
//From http://www.richelbilderbeek.nl/GameBeerWanter.htm
//---------------------------------------------------------------------------
#ifndef QTBEERWANTERMAINDIALOG_H
#define QTBEERWANTERMAINDIALOG_H

#include <memory>

#include <QDialog>

namespace Ui {
  class QtBeerWanterMainDialog;
}

namespace ribi {

class QtBeerWanterWidget;

class QtBeerWanterMainDialog : public QDialog
{
  Q_OBJECT //!OCLINT

public:
  explicit QtBeerWanterMainDialog(QWidget *parent = nullptr);
  QtBeerWanterMainDialog(const QtBeerWanterMainDialog&) = delete;
  QtBeerWanterMainDialog& operator=(const QtBeerWanterMainDialog&) = delete;
  ~QtBeerWanterMainDialog() noexcept;
private:
  std::unique_ptr<Ui::QtBeerWanterMainDialog> ui;
  QtBeerWanterWidget * m_widget;

private slots:
  void ChangeTitle(const QString& title);
  void OnShake(const int x, const int y);
};

} //~namespace ribi

#endif // QTBEERWANTERMAINDIALOG_H
