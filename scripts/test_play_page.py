#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

Looks for the image of the beer in what the browser shows:
the menu must show up, 'Start' must start the game,
a click next to the beer must do nothing
and a click on the beer must move it and give a beer.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

START_TIMEOUT_SECS = 60
N_BEERS = 5
# How well the image of the beer is recognized, at most 1.0.
# This is 0.8 when the cursor, that the game draws, is on top of the beer
# and 0.2 when there is no beer
MIN_MATCH = 0.6
# The number of beers is written in the top left of the game
TEXT_SIZE = (200, 30)


def main():
    url = sys.argv[1]
    # Without the ends of the can, as its corners are transparent
    picture = cv2.imread("PicBeer.png")[11:91, 3:36]
    height, width = picture.shape[:2]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 1300})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def screenshot():
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            return cv2.imdecode(data, cv2.IMREAD_COLOR)

        def find_beer():
            """Get the center of the beer, or None if there is no beer."""
            found = cv2.matchTemplate(screenshot(), picture,
                                      cv2.TM_CCOEFF_NORMED)
            _, match, _, (left, top) = cv2.minMaxLoc(found)
            print(f"Best match with the beer: {match:.2f}")
            if match < MIN_MATCH:
                return None
            return left + width // 2, top + height // 2

        def wait_for_beer():
            deadline = time.time() + START_TIMEOUT_SECS
            while time.time() < deadline:
                place = find_beer()
                if place:
                    return place
                time.sleep(0.5)
            cv2.imwrite("no_beer.png", screenshot())
            raise AssertionError("No beer to be seen")

        def click(place):
            frame.click(position={"x": place[0], "y": place[1]})
            time.sleep(0.5)

        def has_moved(before, after):
            # Also the window shakes, by some pixels
            return max(abs(before[0] - after[0]), abs(before[1] - after[1])) > 9

        print("Waiting for the menu to show up")
        menu_beer = wait_for_beer()

        print("Starting the game")
        # 'Start' is the first button below the beer
        click((menu_beer[0], menu_beer[1] + 51 + 35))
        beer = wait_for_beer()
        assert has_moved(menu_beer, beer), "Still in the menu"

        def get_number_image():
            """What is written at the top left of the game."""
            shot = screenshot()
            # The game is 520 x 520 pixels, in the middle of the page
            left = (shot.shape[1] - 520) // 2
            top = (shot.shape[0] - 520) // 2
            text = shot[top:top + TEXT_SIZE[1], left:left + TEXT_SIZE[0]]
            # Only the text is dark, the background changes color
            return text.max(axis=2) < 110

        no_beers = get_number_image()
        assert no_beers.any(), "The number of beers must be shown"

        print("Clicking next to the beer")
        click((beer[0], beer[1] - 100))
        assert not has_moved(beer, wait_for_beer()), "The beer has moved"

        for i in range(N_BEERS):
            print(f"Clicking on the beer, for beer {i + 1}")
            click(beer)
            new_beer = wait_for_beer()
            assert has_moved(beer, new_beer), "The beer has not moved"
            beer = new_beer
            if i == 0:
                n_different = (get_number_image() != no_beers).sum()
                assert n_different > 5, "The number of beers has not changed"
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
