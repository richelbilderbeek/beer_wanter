#include <boost/test/unit_test.hpp>
#include "beerwantermaindialog.h"
#include <QFile>
#include <cstdlib>

BOOST_AUTO_TEST_CASE(BeerWanterMainDialog_test)
{
  const int screen_width = 640;
  const int screen_height = 400;
  const int sprite_width = 32;
  const int sprite_height = 48;
  const int window_width = 320;
  const int window_height = 200;

  ribi::BeerWanterMainDialog d(
    screen_width,
    screen_height,
    sprite_width,
    sprite_height,
    window_width,
    window_height
  );
  BOOST_CHECK(d.GetWindowWidth() == window_width);
  BOOST_CHECK(d.GetWindowHeight() == window_height);
  BOOST_CHECK(d.GetSpriteWidth() == sprite_width);
  BOOST_CHECK(d.GetSpriteHeight() == sprite_height);
}

BOOST_AUTO_TEST_CASE(BeerWanterMainDialog_check_resources)
{
  BOOST_CHECK(
    QFile::exists(ribi::BeerWanterMainDialog::GetResourceFilename().c_str())
  );
}

BOOST_AUTO_TEST_CASE(BeerWanterMainDialog_click_on_sprite_goes_to_next_level)
{
  ribi::BeerWanterMainDialog d(640, 400, 32, 48, 320, 200);
  BOOST_CHECK(d.GetWindowTitle().find("Beer gotten: 0") != std::string::npos);
  BOOST_CHECK(d.ClickWilBeSuccess()); //Starts with cursor on the sprite
  BOOST_CHECK(d.Click());
  BOOST_CHECK(d.GetLevel() == 2);
  BOOST_CHECK(d.GetWindowTitle().find("Beer gotten: 1") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(BeerWanterMainDialog_click_next_to_sprite_does_nothing)
{
  ribi::BeerWanterMainDialog d(640, 400, 32, 48, 320, 200);
  d.SetCursorPos(0, 0);
  BOOST_CHECK(!d.Click());
  BOOST_CHECK(d.GetLevel() == 1);
}

BOOST_AUTO_TEST_CASE(BeerWanterMainDialog_window_stays_on_screen_when_clamped)
{
  ribi::BeerWanterMainDialog d(340, 220, 8, 8, 320, 200);
  d.SetCursorPos(160, 100);
  for (int level = 0; level != 100; ++level)
  {
    d.SetCursorPos(d.GetSpriteX(), d.GetSpriteY());
    BOOST_REQUIRE(d.Click());
  }
  for (int i = 0; i != 1000; ++i)
  {
    d.ShakeWindow();
    d.ClampWindowToScreen();
    BOOST_REQUIRE(d.GetWindowX() >= 0);
    BOOST_REQUIRE(d.GetWindowY() >= 0);
    BOOST_REQUIRE(d.GetWindowX() <= 20);
    BOOST_REQUIRE(d.GetWindowY() <= 20);
  }
}

BOOST_AUTO_TEST_CASE(BeerWanterMainDialog_cursor_shakes_more_at_higher_levels)
{
  ribi::BeerWanterMainDialog d(640, 400, 32, 48, 320, 200);
  //At the first level, the cursor does not shake
  d.SetCursorPos(100, 100);
  d.ShakeCursor();
  BOOST_CHECK(d.GetCursorX() == 100);
  BOOST_CHECK(d.GetCursorY() == 100);
  for (int level = 1; level != 11; ++level)
  {
    d.SetCursorPos(d.GetSpriteX(), d.GetSpriteY());
    BOOST_REQUIRE(d.Click());
  }
  //At level 11, the cursor moves at most 5 pixels per direction
  for (int i = 0; i != 100; ++i)
  {
    d.SetCursorPos(100, 100);
    d.ShakeCursor();
    BOOST_REQUIRE(std::abs(d.GetCursorX() - 100) <= 5);
    BOOST_REQUIRE(std::abs(d.GetCursorY() - 100) <= 5);
  }
}
