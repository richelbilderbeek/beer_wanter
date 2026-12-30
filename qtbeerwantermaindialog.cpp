#include "qtbeerwantermaindialog.h"

#include "beerwantermaindialog.h"
#include "qtbeerwanterwidget.h"

#include "ui_qtbeerwantermaindialog.h"

ribi::QtBeerWanterMainDialog::QtBeerWanterMainDialog(QWidget *parent)
  : QDialog(parent),
    ui(std::make_unique<Ui::QtBeerWanterMainDialog>()),
    m_widget(std::make_unique<QtBeerWanterWidget>().release()) //Owned by the layout
{
  ui->setupUi(this);
  #ifdef Q_OS_WASM
  //The page is the frame, the player can leave using Escape
  setWindowFlag(Qt::FramelessWindowHint);
  #endif
  ui->beerwanter_layout->addWidget(m_widget);
  setGeometry(
    m_widget->GetBeerWanter()->GetWindowX(),
    m_widget->GetBeerWanter()->GetWindowY(),
    m_widget->GetBeerWanter()->GetWindowWidth(),
    m_widget->GetBeerWanter()->GetWindowHeight()
  );

  connect(
    m_widget, &QtBeerWanterWidget::LevelUp,
    this, &QtBeerWanterMainDialog::ChangeTitle
  );
  connect(
    m_widget, &QtBeerWanterWidget::DoShake,
    this, &QtBeerWanterMainDialog::OnShake
  );
}

//Defined here, as only here the complete type of the user interface is known
ribi::QtBeerWanterMainDialog::~QtBeerWanterMainDialog() noexcept = default;

void ribi::QtBeerWanterMainDialog::ChangeTitle(const QString& title)
{
  setWindowTitle(title);
}

void ribi::QtBeerWanterMainDialog::OnShake(const int x, const int y)
{
  setGeometry(x, y, width(), height());
}
