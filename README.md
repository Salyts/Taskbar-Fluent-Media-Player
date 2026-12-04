<div align="center">

# Taskbar Fluent Media Player

A media player built into the Windows 11 taskbar, styled to fit in with the rest of Windows. **Now with [synced lyrics](#whats-new-in-171)** on the taskbar and in the mini player.

[![Install on Windhawk](https://img.shields.io/badge/Install-Windhawk-2ea043?style=for-the-badge)](https://windhawk.net/mods/taskbar-fluent-media-player)
[![GitHub issues](https://img.shields.io/github/issues/Salyts/Taskbar-Fluent-Media-Player?style=for-the-badge)](https://github.com/Salyts/Taskbar-Fluent-Media-Player/issues)
![Windows 11](https://img.shields.io/badge/Windows-11-0078D4?style=for-the-badge)
![License: MIT](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)
[![Support: Buy me a coffee](https://img.shields.io/badge/Support-Buy%20me%20a%20coffee-80B3D2?style=for-the-badge)](https://buymeacoffee.com/tfmp)

**English** | [Русский](README_RU.md)

<p align="center">
	<img src="https://i.imgur.com/EBms83g.gif" alt="The player on the taskbar" width="40%">
</p>

[What's new](#whats-new-in-171) · [Preview](#preview) · [Features](#features) · [Install](#install) · [Help](#help-and-feedback)

</div>

## What's new in 1.7.1

- **Synced lyrics:** the line being sung, on your taskbar, plus a lyrics button in the mini player.
- **A new color picker:** gradients with up to three colors, five colors from the album cover, and RGB and HEX boxes.
- **Weather and clock:** as parts of their own, anywhere on the taskbar.
- **Hide Windows' own buttons:** Start, Search, Task View, Widgets and the tray items.
- **Round corners by percentage:** from square to a full pill, at any size.
- **Move between monitors:** from the right-click menu, with a position remembered for each.
- **Sturdier:** slow media apps no longer lose album art or button presses, and turning the mod off or updating it can no longer crash Explorer.

## Preview

<!-- New GIFs: put the files in previews/ and delete this line and the closing one below.

| Lyrics | Lyrics mini player |
|---|---|
| ![Lyrics](https://raw.githubusercontent.com/Salyts/Taskbar-Fluent-Media-Player/main/previews/lyrics.gif) | ![Lyrics mini player](https://raw.githubusercontent.com/Salyts/Taskbar-Fluent-Media-Player/main/previews/lyrics-mini.gif) |
| **Color picker** | **Corner radius** |
| ![Color picker](https://raw.githubusercontent.com/Salyts/Taskbar-Fluent-Media-Player/main/previews/color-picker.gif) | ![Corner radius](https://raw.githubusercontent.com/Salyts/Taskbar-Fluent-Media-Player/main/previews/corners.gif) |
| **Right-click menu** | **Weather and clock** |
| ![Right-click menu](https://raw.githubusercontent.com/Salyts/Taskbar-Fluent-Media-Player/main/previews/menu.gif) | ![Weather and clock](https://raw.githubusercontent.com/Salyts/Taskbar-Fluent-Media-Player/main/previews/weather-clock.gif) |

-->

### The settings window

<p align="center">
  <img src="https://i.imgur.com/uocaroF.gif" alt="Right-click the player, then Settings" width="80%">
</p>

### Screenshots

| Dark theme | Light theme |
|---|---|
| ![Dark theme](https://i.imgur.com/mhqfRNn.png) | ![Light theme](https://i.imgur.com/iplchN5.png) |
| ![Dark theme](https://i.imgur.com/d73md9J.png) | ![Light theme](https://i.imgur.com/ZD02C2V.png) |

## Features

<details open>
<summary><b>The player</b></summary>

- Album art, title and artist, playback buttons, an audio visualizer and a progress bar you can click or drag to seek. The bar can show only on hover.
- Buttons for play/pause, previous, next, 5 second rewind and skip, shuffle and repeat. Show only the ones you want, in any order.
- When more than one app is playing, switch between them with a button, a click, or by scrolling over the album art.
- The player hides when nothing is playing, in fullscreen, or after a delay you choose, and comes back when something plays.
- Ignore specific apps, or only show the ones you pick.

</details>

<details>
<summary><b>Placement</b></summary>

- 25 positions: either side of the clock, next to the tray icons, by the Start button, over the taskbar edges and more.
- Pick a monitor with a button, numbered like Windows. Click the selected one again to hide the player.
- Pull the album art, track info, buttons or visualizer out of the player and put each one somewhere else, with its own background and monitor.
- Works on vertical taskbars: the text and album art turn to read along them (or stay upright) and the buttons stack up.
- Drag the player and its parts around on a copy of your taskbar in the settings window.

</details>

<details>
<summary><b>Weather</b></summary>

- The weather from Windows' Widgets button (icon, temperature, condition, or just the icon) as a part of its own, anywhere on the taskbar. Click it to open Widgets. Nothing goes online.
- Show it only when nothing plays, or let it take the player's place until music plays again.

</details>

<details>
<summary><b>Clock</b></summary>

- The time over the date (17:50 over 26/11) as a part of its own, in Windows' own time and date format. Click it to open the calendar.
- Time and date, the time only or the date only, with or without the year, each in its own color. The same placing, background and "only when nothing plays" options as the weather.

</details>

<details>
<summary><b>Lyrics</b></summary>

- Synced lyrics for the song playing, from LRCLIB (a free lyrics site): the line being sung, in the player after the title or as a part of its own anywhere on the taskbar. Each new line rolls up into place, and a long one scrolls. Its font, size and color are yours to set, and it can sit anywhere among the player's parts.
- It hides when a song has no lyrics and comes back with the next one that does. Only the song's title, artist and length are sent, and turning it off keeps the mod offline.
- In the mini player: a lyrics button on every layout, with the lyrics beside the player or under it. Click a line to jump to it.
- To turn it on: **Show lyrics** on the Lyrics page of the settings window, or press the lyrics button in the mini player. Not every song has lyrics.

</details>

<details>
<summary><b>Windows buttons</b></summary>

- Hide Start, Search, Task View and the Widgets button, and in the tray the hidden icons arrow, network and volume, language, the clock and Show desktop.
- Hide the year on the clock's date.

</details>

<details>
<summary><b>Appearance</b></summary>

- Backgrounds: Acrylic, Mica, Mica Alt, Glass, a blurred album cover, a solid color or a gradient, with an optional glow while playing. Acrylic has its own tint and strength.
- The album art can spin like a record while music plays.
- Colors can be `R G B` or hex, can differ between light and dark theme, and can follow the album art or your accent color. Every color picker does gradients and offers the album's colors from five spots of the cover.
- A blurred album cover background can get a dark, light or automatic overlay so the text stays readable.
- Mirror the layout, change the order of the parts, and set sizes, margins and corner radius.
- Scrolling titles that fade at the edges, left, center or right aligned, full font control, and your own text for when there's no title, artist or session.
- Show only the album cover until you hover the player, then it widens to show everything.
- Smooth song changes: the text fades in, the player glides to its new width, and (if you turn it on) the album art morphs between a square cover and a wide thumbnail.
- Album art can show the cover, the app's icon, or an icon of your choice.

</details>

<details>
<summary><b>Visualizer</b></summary>

- Listens to what your PC is playing, or only to the app in the player (Windows 11).
- Bars, a thin line, dots or blocks, in 5 shapes, with 7 color modes (one fills the bars as the song plays) and 6 EQ presets.
- The progress bar can be a visualizer too, with its own bar width, gap, roundness and sensitivity.
- Sits in the player, next to the artist name, or behind the whole player.
- Tune each of its 7 frequency bands, or pick which audio device it listens to.
- Runs at 60, 30 or 15 fps, pauses on battery saver, and stops while the screen is off or a game is fullscreen.

</details>

<details>
<summary><b>Mini player</b></summary>

- Album art, title and artist, a seek bar, playback buttons and the list of what's playing.
- Opens centered over the player or at a fixed spot on screen.
- The seek bar's round handle can be turned off for a plain line.
- 9 layouts: Full, Poster, Cover, Compact, Tile, Small tile, Bar, Pill and Wave, each with a lyrics button, with its own visualizer if you want one, and a seek bar that can be a visualizer too.
- Long titles scroll. Set its width and how thick the seek bar is.
- Acrylic, Mica, Mica Alt, solid, album gradient or blurred cover background.
- A button switches the visualizer between the app in the player and everything on the PC.

</details>

<details>
<summary><b>Mouse and right-click menu</b></summary>

- Bind volume, seeking, skipping 5 seconds, switching apps, opening the menu and more to the wheel and to single, double and middle clicks, separately for the album art and the rest of the player.
- The right-click menu shows repeat and shuffle as submenus or single toggles. Every item is optional and can be reordered, except Settings, which is always last.
- With more than one monitor, "Move to monitor" in the right-click menu sends the player to another one, as a submenu or one click to the next, and it can keep a position for each monitor.

</details>

<details>
<summary><b>Settings window</b></summary>

- Right-click the player and pick Settings. Every option is sorted into pages, and changes show up on the player while you make them.
- It opens on an Overview with every part's switch, and a search box finds any setting.
- Presets to start from, and settings someone shared can be pasted in to try them. Closing with unsaved changes asks whether to save them.
- Comes in 15 languages and follows your Windows language by default.
- Mica, Acrylic, a blurred album cover or a color of your own as the background, with adjustable transparency and blur. Acrylic shows what's behind the window, live wallpapers included.

</details>

## Install

1. Install [Windhawk](https://windhawk.net/).
2. Open **Explore** in Windhawk and search for [Taskbar Fluent Media Player](https://windhawk.net/mods/taskbar-fluent-media-player).
3. Open the mod's page and click **Install**.

## Changelog

See what's new in [CHANGELOG.md](CHANGELOG.md).

## Help and feedback

- [Report a bug or suggest a feature](https://github.com/Salyts/Taskbar-Fluent-Media-Player/issues), or use the bug button in the settings window.
- [Talk about it on the Windhawk Discord](https://discord.com/channels/923944342991818753/1508829079187619840).

## Credits

- Authors: [@Salyts](https://github.com/Salyts) and [@GR0UD](https://github.com/GR0UD)
- Contributors: [@Eliasilyz](https://github.com/Eliasilyz) and [@SpacEagle17](https://github.com/SpacEagle17)
- Special thanks to our [testers community](https://discord.gg/vdSrFVMY6J). We wouldn't be here without you.

## License

[MIT](LICENSE)
