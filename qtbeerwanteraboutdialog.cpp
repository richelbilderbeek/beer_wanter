//---------------------------------------------------------------------------
/*
BeerWanter. A simple game.
Copyright (C) 2005-2026 Richel Bilderbeek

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
#include "qtbeerwanteraboutdialog.h"

#include <memory>

#include <QDialogButtonBox>
#include <QPlainTextEdit>
#include <QVBoxLayout>

#include "beerwantermenudialog.h"

ribi::QtBeerWanterAboutDialog::QtBeerWanterAboutDialog(QWidget *parent)
  : QDialog(parent)
{
  setWindowTitle("About BeerWanter");

  auto text = std::make_unique<QPlainTextEdit>(
    QString::fromStdString(BeerWanterMenuDialog().GetAboutText())
  );
  text->setReadOnly(true);

  auto buttons = std::make_unique<QDialogButtonBox>(QDialogButtonBox::Close);
  connect(buttons.get(), &QDialogButtonBox::rejected, this, &QDialog::reject);

  //This dialog becomes the owner of all
  auto layout = std::make_unique<QVBoxLayout>();
  layout->addWidget(text.release());
  layout->addWidget(buttons.release());
  setLayout(layout.release());
}
