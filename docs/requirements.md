<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Beer Wanter.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L236) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L244) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L253) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L262) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L276) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L289) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L298) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L308) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L323) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L348) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Beer Wanter is a game in which you have to click on a beer | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L374) |
| R2.2 | The goal of the player is to get as many beers as possible: each click on the beer gives one beer | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L380) |
| R2.3 | The game is played by clicking with the mouse: only a click on the beer gives a beer, a click next to it does nothing | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L393) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/game.png) |

## 3. Beer

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with a beer in the middle of [the screen](#4-screen), on which the player can click at once | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L410), [2](screenshots/game.png) |
| R3.2 | After each click on the beer, it moves to a random place, where it can be seen completely | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L421) |
| R3.3 | The more beers the player has gotten, the harder it becomes to click on the next one: the mouse cursor shakes. With `n` beers, it moves up to `n / 2` pixels (rounded down) in each direction, in each step | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L437) |
| R3.4 | With enough beers, the window shakes too. With `n` beers, it moves up to `n / 4` pixels (rounded down) in each direction, in each step | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L448) |
| R3.5 | Time passes in the game in steps of 20 milliseconds | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L459) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu, that shows the beer and has the buttons 'Start', 'About' and 'Quit' | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L473), [2](screenshots/menu.png) |
| R4.2 | When the player leaves the game, the menu is shown again | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L488) |
| R4.3 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L502) |
| R4.4 | The background of the game is yellow at the start, and slowly changes color | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L520), [2](screenshots/game.png) |
| R4.5 | The window of the game has a fixed size of 520 x 520 pixels, or smaller when the screen is smaller | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L542) |
| R4.6 | In the desktop version, the title of the window shows how many beers the player has gotten | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L551), [2](screenshots/game.png) |
| R4.7 | In the browser version, which has no title of the window, the screen of the game shows how many beers the player has gotten | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L562) |
| R4.8 | The image of the beer is AI generated, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L570), [2](screenshots/game.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/beer_wanter> | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L579) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L585) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L591) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L598) |
| R5.5 | Beer Wanter has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L605) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L627) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L641) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L648) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L655) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/beer-wanter) | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L662) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L668) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L675) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L683) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L690) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L696) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L702) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L708) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L714) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L720) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L726) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L737) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L745) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L752) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L759) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L767) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L774), [2](screenshots/menu.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/beer_wanter/blob/main/beer_wanter_test.cpp#L791), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/beer_wanter/issues/4) |

<!-- markdownlint-enable MD013 -->
