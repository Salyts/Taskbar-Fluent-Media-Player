# Sending an update to the Windhawk market

Windhawk only accepts an update from the account in the mod's `@github`, so this has to come from **Salyts**. The pull request must change just one file.

1. Update your fork, `Salyts/windhawk-mods`, from `ramensoftware/windhawk-mods`.
2. Copy `taskbar-fluent-media-player.wh.cpp` over `mods/taskbar-fluent-media-player.wh.cpp`.
3. Commit it with the commit message below, then open a pull request. Keep the pull request template and paste the changelog items below between its changelog markers.
4. Fix anything the automatic checks flag: any warning fails them. Then answer the AI review on the pull request, and comment `/ready-for-reviewer` once it's addressed.

## Commit message

```
Taskbar Fluent Media Player v1.7.1

Synced lyrics, weather and clock parts, hiding Windows' own taskbar buttons, a new color picker with gradients, smooth song changes and lighter on power.
```

## Pull request text

```markdown
## Changelog

<!-- changelog:start -->

* Lyrics (off by default): synced lyrics from lrclib.net, in the player or as a part of their own, and in the mini player (a lyrics button on every layout).
* Color picker: gradients with up to three colors, five colors from the album cover, RGB and hex boxes.
* Corner radius as a share of the size, so 50% is fully round.
* Right-click menu: next monitor in one click or a submenu, a position for each monitor, and its own items can be reordered.
* Fix: slow media apps (anything taking over 50 ms to answer) were treated as errors, losing album art, song details or button presses (also in 1.7.0).
* Fix: the settings window opened at a fixed size that could hang off smaller screens; it now keeps the size it was closed at and fits the screen.
* Fix: the visualizer behind the player stuck out past its edge at some bar widths (layout rounding made the bars wider than the size the fit was worked out from).
* Fix: hiding Search could also hide the tray's icons on some builds; a Search inside the tray is left alone.
* Fix: the player went to the far right of the tray with any taskbar position on Windows 11 26H2 (the taskbar frame is the XAML root there).
* Fix: the visualizer reopens its capture after an audio device returns.
* Mini player keyboard shortcut, button alignment, and %album:20% / %album:clean% in the text formats.
* Lyrics: font, size, weight and color options like the Info's, and a place in the player's drag order (Layout page).
* Fix: mini player "Show media sessions list" and "Show icon tray" now work in every layout (Bar, Tile, Small tile, Pill, Wave).
* Settings window: the lyrics have a page of their own after Visualizer (placement first, like the other parts of the player), linked from Overview.
* Fix: timers still running when the mod was turned off or updated could crash Explorer.
* Mini player: centered over the player, and the seek bar's knob can be turned off.
* Mini player: buttons for the media sessions list and the right-click menu.
* Settings window: ten presets, each drawn as a small player with the current song.
* Layout page: a clearer copy of the taskbar, and the player can be dropped on either side of a part.
* Fix: Explorer could crash after the mod was updated or turned off if a copy of the player had been left on a taskbar.
* Weather: the weather from Windows' Widgets button as a part of its own, anywhere on the taskbar. It can show only when nothing plays, or take the player's place.
* Clock: the time over the date as a part of its own, in Windows' own format, with or without the year, in its own colors.
* Hide Windows' own buttons: Start, Search, Task View, Widgets and tray items, and the year on the clock. The Layout page shows them and lets you place parts around them.
* Smooth song changes: the text fades and the player glides to its new width instead of jumping.
* Karaoke lyrics (off by default): words light up as they're sung, adapted from Dynamic Island for Windows (MIT). Lyrics found are kept in the mod's storage folder, up to 25 MB, and can be turned off.
* Right-click menu: a sleep timer, and Find song (YouTube, YouTube Music, Spotify, copy its name).
* Pause when headphones disconnect, extra lyrics timing on Bluetooth, and switching the output device with the wheel or a click.
* Mini player: a wavy seek bar. Album art can flip on a new song.
* Fix: lyrics saved as missing after a failed lookup, and unloading waiting for a slow web request.
* Backgrounds: Acrylic and Glass blur what's behind the taskbar, Mica shows the blurred wallpaper; Acrylic has separate tint and strength. Hover keeps the background.
* New looks: album art that spins like a record, a glow while playing, morphing album art, a compact mini player with its own visualizer, a seek bar that can be a visualizer.
* Progress bar: its own background color, hide when idle, show or grow on hover, or sit in the text as its own line.
* Lighter on power: visualizer frame rate, pause on battery saver, nothing animates with the screen off.
* Fixes: stale song after quick skips, settings saved safely, visualizer with Wave Link/Voicemeeter, the Layout page's taskbar copy, the player's width with only the cover in it, GitHub #114 to #117 and more. Full list: https://github.com/Salyts/Taskbar-Fluent-Media-Player/blob/main/CHANGELOG.md

<!-- changelog:end -->
```

## Since the released 1.7.1

For the next pull request. Raise `@version` first: Windhawk only offers an update when it changes.

```markdown
* Weather from Open-Meteo for a typed place, with a forecast on click.
* Lyrics: hide while paused, faded ends, romaji or original script, margin and offset; Arabic and Persian lines start at their right end.
* A second button list for when unsupported buttons are hidden; padding and size for parts on their own.
* If Explorer closes twice right after the mod starts, the mod stays off and says so. It also says when it can't start or reach the taskbar on a new Windows version.
* Fix: album covers that stayed missing when they came after the song's details, or couldn't be read at first.
* Fix: lyrics didn't follow a skip or a repeat with the progress bar, time and mini player off.
```

## Worth telling the reviewers

- `LastStart`, `NoticeSymbols` and `NoticeTaskbar` in mod storage belong to the crash-loop guard and its messages (`WTSSendMessageW`, which doesn't wait, so nothing of the mod runs after it).
- Two servers are contacted, over HTTPS: api.open-meteo.com and its geocoding and air quality hosts, only with "Weather source" set to Open-Meteo (off by default; only the typed place is sent), and lrclib.net (a free lyrics site), only while lyrics are shown: lyrics are off by default, and "Get lyrics from LRCLIB" turns the requests off. Only the song's title and artist are sent, in up to three lookups per song. "Report a bug" copies a report to the clipboard and opens the mod's Discord invite in the browser.
- Settings saved in the settings window live in mod storage (`Wh_SetStringValue`), in a printable format that portable Windhawk keeps intact. Edits on Windhawk's Settings tab still come in, including ones made while the mod was off.
