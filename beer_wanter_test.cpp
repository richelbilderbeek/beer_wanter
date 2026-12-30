// The test of each requirement of Beer Wanter, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <cstdlib>
#include <map>
#include <set>
#include <stdexcept>

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QLabel>
#include <QMouseEvent>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QSignalSpy>

#include "beerwantermaindialog.h"
#include "beerwantermenudialog.h"
#include "qtbeerwanteraboutdialog.h"
#include "qtbeerwantermaindialog.h"
#include "qtbeerwantermenudialog.h"
#include "qtbeerwanterwidget.h"

using ribi::BeerWanterMainDialog;
using ribi::QtBeerWanterAboutDialog;
using ribi::QtBeerWanterMainDialog;
using ribi::QtBeerWanterMenuDialog;
using ribi::QtBeerWanterWidget;

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("beer_wanter_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "beer_wanter_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

/// The rules of the game, without a window.
/// The beer is 40 x 100 pixels, the window is 520 x 520 pixels
BeerWanterMainDialog create_game() { return {1920, 1080, 40, 100, 520, 520}; }

/// Put the cursor on the beer and click
void get_beer(BeerWanterMainDialog& g)
{
  g.SetCursorPos(g.GetSpriteX(), g.GetSpriteY());
  if (!g.Click()) throw std::runtime_error("Missed the beer");
}

/// How many pixels the cursor moves at most in one step
int get_max_cursor_shake(BeerWanterMainDialog& g)
{
  int furthest{0};
  for (int i = 0; i != 10000; ++i)
  {
    g.SetCursorPos(0, 0);
    g.ShakeCursor();
    furthest = std::max({furthest, std::abs(g.GetCursorX()), std::abs(g.GetCursorY())});
  }
  return furthest;
}

/// How many pixels the window moves at most in one step
int get_max_window_shake(BeerWanterMainDialog& g)
{
  int furthest{0};
  for (int i = 0; i != 10000; ++i)
  {
    const int x{g.GetWindowX()};
    const int y{g.GetWindowY()};
    g.ShakeWindow();
    furthest = std::max({furthest, std::abs(g.GetWindowX() - x), std::abs(g.GetWindowY() - y)});
  }
  return furthest;
}

QtBeerWanterWidget& get_widget(QtBeerWanterMainDialog& d)
{
  return *d.findChild<QtBeerWanterWidget*>();
}

/// Move the mouse to a place in the game and click there, as a player does
void click(QtBeerWanterWidget& w, const QPoint& p)
{
  QMouseEvent move(QEvent::MouseMove, p, w.mapToGlobal(p), Qt::NoButton, Qt::NoButton, {});
  QCoreApplication::sendEvent(&w, &move);
  QTest::mouseClick(&w, Qt::LeftButton, {}, p);
}

void click_beer(QtBeerWanterWidget& w)
{
  const BeerWanterMainDialog& g{*w.GetBeerWanter()};
  click(w, {g.GetSpriteX() + g.GetSpriteWidth() / 2, g.GetSpriteY() + g.GetSpriteHeight() / 2});
}

/// The number of beers that the player has gotten
int count_beers(const BeerWanterMainDialog& g) { return g.GetLevel() - 1; }

void press(QtBeerWanterMenuDialog& d, const QString& button_name)
{
  d.findChild<QPushButton*>(button_name)->click();
}

/// Get the window that is shown, assuming there is one of this type
template <class T> T * find_window()
{
  for (QWidget * const w: QApplication::topLevelWidgets())
  {
    T * const window{qobject_cast<T*>(w)};
    if (window && window->isVisible()) return window;
  }
  return nullptr;
}

} // namespace

class beer_wanter_test : public QObject
{
  Q_OBJECT

private slots:

  void game_can_be_played()
  {
    QtBeerWanterMainDialog d;
    d.show();
    QVERIFY(QTest::qWaitForWindowExposed(&d));
    for (int i = 0; i != 10; ++i)
    {
      click_beer(get_widget(d));
      QTest::qWait(50);
    }
    QCOMPARE(count_beers(*get_widget(d).GetBeerWanter()), 10);
    QVERIFY(d.isVisible());
  }

  void menu_can_be_quit()
  {
    QtBeerWanterMenuDialog d;
    const QSignalSpy spy(&d, &QDialog::finished);
    d.show();
    press(d, "button_quit");
    QVERIFY(!d.isVisible());
    QCOMPARE(spy.count(), 1);
  }

  void colors_stay_valid()
  {
    for (int i = 0; i != 1000; ++i)
    {
      const int dark{ribi::Modify(0)};
      QVERIFY(dark == 0 || dark == 1);
      const int bright{ribi::Modify(255)};
      QVERIFY(bright == 254 || bright == 255);
    }
  }

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/beer_wanter/(blob/main/beer_wanter_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Beer Wanter is a game in which you have to click on a beer
  void game_is_about_clicking_on_a_beer()
  {
    QVERIFY(read("docs/README.md").contains("Beer Wanter is a game in which you have to click on a beer"));
  }

  /// Tests R2.2: Each click on the beer gives one beer
  void click_on_beer_gives_one_beer()
  {
    QtBeerWanterMainDialog d;
    QtBeerWanterWidget& w{get_widget(d)};
    for (int n_beers = 0; n_beers != 10; ++n_beers)
    {
      QCOMPARE(count_beers(*w.GetBeerWanter()), n_beers);
      click_beer(w);
    }
    QCOMPARE(count_beers(*w.GetBeerWanter()), 10);
  }

  /// Tests R2.3: Only a click on the beer gives a beer, a click next to it does nothing
  void click_next_to_beer_does_nothing()
  {
    QtBeerWanterMainDialog d;
    QtBeerWanterWidget& w{get_widget(d)};
    const BeerWanterMainDialog& g{*w.GetBeerWanter()};
    const QRect beer(g.GetSpriteX(), g.GetSpriteY(), g.GetSpriteWidth(), g.GetSpriteHeight());
    for (const QPoint& p: {
      QPoint(beer.left() - 5, beer.center().y()), QPoint(beer.right() + 5, beer.center().y()),
      QPoint(beer.center().x(), beer.top() - 5), QPoint(beer.center().x(), beer.bottom() + 5) })
    {
      click(w, p);
      QCOMPARE(count_beers(g), 0);
      QCOMPARE(QPoint(g.GetSpriteX(), g.GetSpriteY()), beer.topLeft());
    }
  }

  /// Tests R3.1: The game starts with a beer in the middle, on which the player can click at once
  void game_starts_with_beer_in_the_middle()
  {
    QtBeerWanterMainDialog d;
    const BeerWanterMainDialog& g{*get_widget(d).GetBeerWanter()};
    const QRect beer(g.GetSpriteX(), g.GetSpriteY(), g.GetSpriteWidth(), g.GetSpriteHeight());
    const QPoint distance{beer.center() - get_widget(d).rect().center()};
    QVERIFY(distance.manhattanLength() <= 2);
    QVERIFY(g.ClickWilBeSuccess());
  }

  /// Tests R3.2: After each click on the beer, it moves to a random place, where it can be seen completely
  void beer_moves_to_a_random_place()
  {
    BeerWanterMainDialog g{create_game()};
    const QRect window(0, 0, g.GetWindowWidth(), g.GetWindowHeight());
    std::set<std::pair<int, int>> places;
    for (int i = 0; i != 1000; ++i)
    {
      get_beer(g);
      const QRect beer(g.GetSpriteX(), g.GetSpriteY(), g.GetSpriteWidth(), g.GetSpriteHeight());
      QVERIFY(window.contains(beer));
      places.insert({beer.x(), beer.y()});
    }
    QVERIFY(places.size() > 900);
  }

  /// Tests R3.3: With `n` beers, the cursor moves up to `n / 2` pixels in each step
  void cursor_shakes_more_with_more_beers()
  {
    BeerWanterMainDialog g{create_game()};
    for (int n_beers = 0; n_beers != 12; ++n_beers)
    {
      QCOMPARE(get_max_cursor_shake(g), n_beers / 2);
      get_beer(g);
    }
  }

  /// Tests R3.4: With `n` beers, the window moves up to `n / 4` pixels in each step
  void window_shakes_more_with_more_beers()
  {
    BeerWanterMainDialog g{create_game()};
    for (int n_beers = 0; n_beers != 24; ++n_beers)
    {
      QCOMPARE(get_max_window_shake(g), n_beers / 4);
      get_beer(g);
    }
  }

  /// Tests R3.5: Time passes in the game in steps of 20 milliseconds
  void time_passes_in_steps_of_20_milliseconds()
  {
    QtBeerWanterMainDialog d;
    QSignalSpy steps(&get_widget(d), &QtBeerWanterWidget::DoShake);
    QElapsedTimer stopwatch;
    stopwatch.start();
    QTRY_VERIFY_WITH_TIMEOUT(steps.count() >= 50, 20000);
    // A slow computer may take longer. Never shorter, except for the
    // step that is already under way and that Qt rounds the time a bit
    QVERIFY2(stopwatch.elapsed() >= 45 * 20, qPrintable(QString::number(stopwatch.elapsed())));
    QVERIFY(read("qtbeerwanterwidget.cpp").contains("m_timer.start(20)"));
  }

  /// Tests R4.1: The game starts with a menu, that shows the beer and has three buttons
  void menu_has_beer_and_buttons()
  {
    const QtBeerWanterMenuDialog d;
    QCOMPARE(d.windowTitle(), QString("BeerWanter"));
    QCOMPARE(d.findChild<QLabel*>("label_title")->pixmap().toImage(),
      QPixmap(QString::fromStdString(BeerWanterMainDialog::GetResourceFilename())).toImage());
    QStringList texts;
    for (const QPushButton * const button: d.findChildren<QPushButton*>())
    {
      texts << button->text().remove('&');
    }
    QCOMPARE(texts, QStringList({"Start", "About", "Quit"}));
  }

  /// Tests R4.2: When the player leaves the game, the menu is shown again
  void menu_is_shown_after_the_game()
  {
    QtBeerWanterMenuDialog menu;
    menu.show();
    press(menu, "button_start");
    QtBeerWanterMainDialog * const game{find_window<QtBeerWanterMainDialog>()};
    QVERIFY(game);
    QVERIFY(!menu.isVisible());
    QTest::keyClick(game, Qt::Key_Escape);
    QVERIFY(menu.isVisible());
    QVERIFY(!find_window<QtBeerWanterMainDialog>());
  }

  /// Tests R4.3: 'About' shows the version of the game, its history and its license
  void about_shows_version_history_and_license()
  {
    QtBeerWanterMenuDialog menu;
    menu.show();
    press(menu, "button_about");
    QtBeerWanterAboutDialog * const about{find_window<QtBeerWanterAboutDialog>()};
    QVERIFY(about);
    const QString text{about->findChild<QPlainTextEdit*>()->toPlainText()};
    const QString version{QString::fromStdString(ribi::BeerWanterMenuDialog().GetVersion())};
    QVERIFY(text.contains("BeerWanter, version " + version));
    QVERIFY(text.contains("2005-11-16: version 1.0"));
    QVERIFY(text.contains(": version " + version + ":"));
    QVERIFY(text.contains("GNU General Public License, version 3"));
    about->reject();
    QVERIFY(menu.isVisible());
  }

  /// Tests R4.4: The background of the game is yellow at the start, and slowly changes color
  void background_changes_color()
  {
    QtBeerWanterMainDialog d;
    QtBeerWanterWidget& w{get_widget(d)};
    const auto get_background = [&w]() { return w.grab().toImage().pixelColor(0, 0); };
    const QColor first{get_background()};
    QVERIFY(first.red() >= 254 && first.green() >= 225 && first.blue() <= 1);
    QColor previous{first};
    std::set<QRgb> colors;
    for (int i = 0; i != 200; ++i)
    {
      const QColor now{get_background()};
      QVERIFY(std::abs(now.red() - previous.red()) <= 1);
      QVERIFY(std::abs(now.green() - previous.green()) <= 1);
      QVERIFY(std::abs(now.blue() - previous.blue()) <= 1);
      colors.insert(now.rgb());
      previous = now;
    }
    QVERIFY(colors.size() > 5);
  }

  /// Tests R4.5: The window of the game has a fixed size of 520 x 520 pixels, or smaller when the screen is smaller
  void window_has_a_fixed_size()
  {
    QtBeerWanterMainDialog d;
    QCOMPARE(d.size(), QSize(520, 520));
    QCOMPARE(get_widget(d).minimumSize(), QSize(520, 520));
    QCOMPARE(get_widget(d).maximumSize(), QSize(520, 520));
  }

  /// Tests R4.6: The title of the window shows how many beers the player has gotten
  void title_shows_the_number_of_beers()
  {
    QtBeerWanterMainDialog d;
    for (int n_beers = 0; n_beers != 10; ++n_beers)
    {
      QVERIFY(d.windowTitle().endsWith(QString("Beer gotten: %1").arg(n_beers)));
      click_beer(get_widget(d));
    }
  }

  /// Tests R4.7: In the browser version, the screen shows how many beers the player has gotten
  void browser_version_shows_the_number_of_beers()
  {
    // Only the WebAssembly version has this code, which is tested by 'scripts/test_play_page.py'
    QVERIFY(read("qtbeerwanterwidget.cpp").contains("QString(\"Beer gotten: %1 (Esc to quit)\")"));
    QVERIFY(read("scripts/test_play_page.py").contains("The number of beers must be shown"));
  }

  /// Tests R4.8: The image of the beer is AI generated
  void beer_is_ai_generated()
  {
    // 'PicBeer.png' is made from this file
    QVERIFY(read("PicBeer.svg").contains("drawn by the AI Claude for Beer Wanter"));
    const QtBeerWanterWidget w;
    QCOMPARE(QSize(w.GetBeerWanter()->GetSpriteWidth(), w.GetBeerWanter()->GetSpriteHeight()), QSize(39, 102));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/beer_wanter>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/beer_wanter\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("CMakeLists.txt").contains("find_package(Qt6 6.4 REQUIRED"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Beer Wanter has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    const QStringList filenames{folder.entryList({"*.cpp", "*.h"})};
    QVERIFY(filenames.contains("qtmain.cpp"));
    for (const QString& filename: filenames)
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    QVERIFY(!read(".github/workflows/check_build.yaml").contains("qt[^/]*"));
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build.yml").contains("desktop:"));
    QVERIFY(read(".github/workflows/build.yml").contains("windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("beer_wanter_windows.zip"));
    QVERIFY(read(".github/workflows/build.yml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build.yml").contains("wasm:"));
    QVERIFY(read("docs/play.md").contains("src=\"game/BeerWanterDesktop.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/beer-wanter"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/beer_wanter/beer_wanter.deb"));
    QVERIFY(read("debian/control").contains("Package: beer-wanter"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: beer_wanter_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("cmake --build build"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("ctest --test-dir build"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build.yml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build.yml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build.yml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/beer_wanter.css\""));
    const QString style{read("docs/stylesheets/beer_wanter.css")};
    QVERIFY(style.contains("url(\"../PicBeer.png\")"));
    QVERIFY(read_bytes("docs/PicBeer.png") == read_bytes("PicBeer.png"));
    // The yellow gradient is that of the menu
    for (const QString color: { "#ffff00", "#ffc500" })
    {
      QVERIFY2(read("qtbeerwantermenudialog.ui").contains(color), qPrintable(color));
      QVERIFY2(style.contains(color), qPrintable(color));
    }
  }
};

QTEST_MAIN(beer_wanter_test)
#include "beer_wanter_test.moc"
