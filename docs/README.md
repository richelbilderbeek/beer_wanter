# Beer Wanter

Beer Wanter is a game in which you have to click on a beer
and is one of
[Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![The menu of Beer Wanter](screenshots/menu.png)

![Beer Wanter](screenshots/game.png)

Beer Wanter is written in C++ using Qt.

- [Play in your browser](play.md) or at [itch.io](https://richelbilderbeek.itch.io/beer-wanter)
- [Download the Windows version](https://richelbilderbeek.github.io/beer_wanter/beer_wanter_windows.zip): unzip it and run `BeerWanterDesktop.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/beer_wanter/beer_wanter.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/beer_wanter/beer_wanter.deb
sudo apt install ./beer_wanter.deb
```

Then start Beer Wanter from the menu, or run `beer_wanter`.
To remove it again, run `sudo apt remove beer-wanter`.
