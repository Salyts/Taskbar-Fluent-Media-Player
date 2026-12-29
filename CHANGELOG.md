# Changelog

## 1.7.1

### New: Taskbar style

- **Your own look for Windows' taskbar** (Taskbar page, off by default): the whole taskbar, a floating bar, or islands behind each group of icons. Islands grow and shrink with a glide as apps open and close.
- **Eight looks to start from:** Windows, Islands, Glass, Now playing (the album cover's colors), Aurora, Outline, Ink and See-through. Each is drawn as a small taskbar, and one click takes you back.
- **Or make your own:** solid, gradient, Acrylic, Mica or Glass, corners, an edge line, app icons from 16 to 32 pixels (Windows loads them at that size, so they stay sharp), and app buttons with a corner radius of your own, the player's, square, rounded or round. The small lines under open apps can be hidden, also in the popup of the "..." button.
- **App icons on the left, in the middle or on the right** (Taskbar page): Start and the apps move together, whatever is set in Windows. On a taskbar at the side that's top, middle and bottom. The Layout page's taskbar copy shows the open apps in a box of their own: drag it to the left, the middle or the right, and the rest slides aside. With Widgets hidden, a player next to the Widgets button sits at the taskbar's start, or right after the apps when those are on the left.
- **The apps behind one "..." button** (Layout page, App icons, off by default; needs "Style the taskbar"). Windows' own button for apps that don't fit: click it to see them all. It goes where the apps go: left, middle, right or far right. Windows' thin lines beside it are hidden.
- **Apps at the far right**, after the clock. Dragging their box on the Layout page moves only the apps, and what you drag there stays inside the taskbar copy.
- **The middle, with room of its own.** "Taskbar - Middle" is a new spot for the player and every part. It isn't an overlay: they stay off the apps, the tray and each other, and move over when the apps reach them. With the apps in the middle too, they're centered together.
- **App icons that stay put.** With the apps in the middle or on the right, some widths put them on half a pixel: the mod kept correcting itself, gave up, and they went back to the left.
- **Width and padding.** Make the bar shorter than the screen, and set the padding on the left and right (top and bottom when the taskbar is on the side). Windows' icons, the tray, the player and the widgets all move in with it, so nothing sits past the bar's ends. The padding counts from what you see of a button: at 0 the first one, the "..." button too, touches the bar's edge, without the empty pixels Windows keeps around it.
- **Width of the whole taskbar.** The "Whole taskbar" shape has a width too, like the floating bar: at 65% it stays on the screen's edge, in the middle, and the icons and the tray move in with it.
- **Use the player's corners everywhere** (Appearance page): one switch gives the album art, the buttons, the widgets, the taskbar and its app buttons the player's corner radius, instead of their own.
- **A new song's colors flow in.** With the album's colors, the taskbar's background, its edge line and the player's own background change over from the old song's colors instead of jumping.
- It's made for the bottom, top, left and right edges and for several monitors. Turning it off gives Windows' look back.
- It waits while the Windows 11 Taskbar Styler mod is on, as two mods can't both draw the taskbar.

### New: karaoke, sleep timer and more

- **Click the lyrics to see them all.** A popup with only the song's lyrics opens over them, follows along, and takes you to any line you click. A second click closes it.
- **Lyrics that stay open in the mini player** (Mini player page, Lyrics; off by default). It opens with the lyrics every time, also after a restart. The lyrics button in the mini player is the same switch now, so it remembers too.
- **Click the visualizer for a big one** in the same colors, with the song, its controls, and the four styles as small pictures to pick from.
- **Dots and blocks look different now:** dots are round, with the unlit ones faint, and blocks are flat, like a level meter.
- **Settings in a part's right-click menu** opens that part's own settings.
- **Save closes the settings window** once your changes are kept.
- **A round handle on the progress bar** (Progress bar page, off by default): it marks the song's place while the pointer is over the bar. The mini player's handle now also shows only then.
- **Tidier when nothing plays.** A small music note takes the cover's place instead of a second play icon, and the buttons are dim until something plays.
- **Smaller when the taskbar is full** (Layout, When it shows, off by default). When the apps reach the player, only the cover and the play button stay, and it grows back once there's room again (#153, #137).
- **The progress bar as the player's outline.** Progress bar page, Position: "Around the player, as its outline". The outline fills clockwise from the top as the song plays, in the bar's color, gradient and thickness (up to 6 px), with any look. It takes the place of the glow, and is for looking at: it can't be dragged.
- **Colors that show the song's progress.** Every color picker has a third fill next to Solid and Gradient: Progress. What's played gets the left color, the rest the right one, and a middle color makes the played part a gradient. It works for the title, artist, lyrics, icons, visualizer, widgets, backgrounds, the taskbar and its edge line, for songs and videos alike. A live stream without a length stays in the right color.
- **Karaoke lyrics.** "Light up the words as they're sung" (Lyrics page) lights the line letter by letter, on the taskbar and in the mini player. LRCLIB knows the time of each word for many songs. Where your version of a song has none, the times come from another version of it, found by the words themselves. Otherwise they're estimated from what's sung, breaths at commas and the pace of the lines around.
- **Lyrics kept on this PC** (on by default). Lyrics found once show at once the next time, also without internet. Up to 25 MB in the mod's own folder, only on this PC, looked up again after 90 days. "Keep lyrics on this PC" off deletes them.
- **Extra timing on Bluetooth.** Its own timing for the lyrics while the sound plays on a Bluetooth device (Lyrics page).
- **Sleep timer** in the right-click menu: pauses everything after 15, 30, 45, 60 or 90 minutes, or at the end of the song. The menu shows the time left.
- **Find song** in the right-click menu: looks the song up on YouTube, YouTube Music or Spotify, or copies its name.
- **Pause when headphones disconnect** (Controls), for Bluetooth speakers too. Off by default.
- **Switch output device** as a wheel action, and "Next output device" as a click action.
- **Seek bar style** in the mini player: a line, a wave, or bars that move with the music. With the wave, the played part is a wave that runs along while music plays and lies flat while it's paused.
- **Flip the album art on a new song** (Appearance, On a new song): the cover turns over like a card.
- **Weather forecast:** daylight, today's chance of rain and the moon.
- **More words for the text widgets:** `%mic%` and `%camera%` name the apps using the microphone and the camera, `%moon%` shows the moon.

If you arranged the right-click menu yourself, tick Sleep timer and Find song under Right-click menu.

### Text widgets

- **PC stats, battery, volume, and time and text.** Four more parts on the Widgets page, off by default, placed anywhere like the clock, each with its own monitor, font size, color and background.
  - **PC stats:** CPU, memory, graphics and network use. Click it for Task Manager.
  - **Battery:** this PC's battery and those of connected Bluetooth devices, where Windows knows them. The text turns red when one runs low, and the part goes away while there is none.
  - **Volume:** scroll over it to change it, middle-click to mute. A click lists the output devices, goes to the next one, or mutes.
  - **Time and text:** a timer, the week number, another city's time, the first two lines of a text file, or your own words. A click starts the timer, opens the calendar, or opens a program or link.
- **All widgets at once.** Corner radius and hover effect for every widget in one place, at the top of the Widgets page. Each widget's own are there too, also with the "Inherit" background, where they were hidden before.
- **Stacks: several parts in one container.** The clock, weather, battery, album art or any other parts on their own can sit side by side on one background. Drop a part on another one in the taskbar copy (Layout), or pick "Stack with" in its settings. The first one sets the place and the look, and one that hides leaves no gap. On a side taskbar they stand above each other.
- **Your own text in each.** Words between % signs become live values and | starts a second line: `CPU %cpu%|RAM %ram%`. Every word works in all four, and so do your own formats, like `%date:ddd d MMM%`.
- **More words.**
  - Graphics card: `%gputemp%` (`%gputemp:f%` for Fahrenheit), `%vram%`, `%vramused%`, `%vramtotal%`.
  - Memory: `%ramused%`, `%ramtotal%`. Disk: `%disk%`, `%diskread%`, `%diskwrite%`.
  - Network: `%net%` is down and up together, and `%down:mbit%` shows megabits.
  - Battery: `%batterytime%` is the time left, `%watts%` the power going in or out.
  - The song: `%title%`, `%artist%`, `%album%`. The date: `%dayofyear%`.
  - Another city in your own format: `%zone:Tokyo:ddd HH:mm%`. Dates and times can be mixed in one format.
- They read their values away from the taskbar's own thread, not at all with the screen off or while hidden for a fullscreen app, and four times less often on battery saver.

### Clock

- **Your own formats.** Time format and Date format on the Clock card, like `HH:mm:ss` or `ddd d MMM`. With seconds in it, the clock ticks every second. Empty keeps Windows' own format.

### Settings window

- **Tidied up.** Every page is sorted into short cards with room between them, and the names are shorter. What decides when the player shows, its place and its size is on one page (Layout), and so is everything for a taskbar on the side. Presets has a page of its own.
- **One dropdown instead of switches that cancel each other:** the seek bar's style, what shows on a new song, what the second line shows, what scrolls, when a widget shows, and more. Your settings carry over.
- **Page names:** Album art is Media, Behaviour & Clicks is Controls, Context menu is Right-click menu, Custom widgets is Widgets, Mini player menu is Mini player, and Other is Settings.
- **"New" badges.** What a release added has a badge, and so does its page in the sidebar, until you've seen that page once.
- **Click anywhere on a switch's row** to flip it, not only the switch. In a card that folds, the arrow opens and closes it. The settings inside such a card use its whole width now.
- **Reset all settings** (Settings) puts everything back to how the mod came, Windows' taskbar too. Before, it copied Windhawk's Settings tab, so anything ever changed there came back.
- The sidebar fades out at the top and bottom while there's more to scroll to, like the pages.
- "Acrylic strength" and "Material opacity" also show when only the lyrics use such a background.

### Fixed

- **A visualizer that stood still.** On its own, on the same spot as the player and ahead of it, its bars never moved. The title's scrolling and the progress bar stopped the same way in parts placed there, and after "Restart Player".
- **Windows 11 21H2.** The mod never showed up on builds that lack one of Windows' internal functions (#148). It finds the taskbar's element another way there.
- **At the edge of a dock.** With a theme that makes the taskbar shorter, "Left edge", "Right edge" and "Center" follow the visible bar instead of the whole screen (#134). If you moved the player there with "Player offset" (now "Nudge"), set that back to 0.
- **Skip 5 seconds** back or forward could land in the wrong place, or at the start of the song, as it counted from the media app's last report. It counts from where the song is now.
- **Lyrics and the progress bar at another speed.** With a video or podcast at 1.25× or 2× they fell behind. They follow the playback speed now, and so does the sleep timer's "end of the song".
- **A long title after a short one** stayed cut to the short one's width in a player with a maximum width.
- **Windhawk's editor** no longer says "The Clang Language Server server crashed" with the mod's code open.
- **The visualizer at a low volume** moves as much as at full volume (#135). "Same movement at a low volume" on the Visualizer page turns that off.
- **An outline bigger than the player.** "Glow while playing" (also in the Neon preset), the shiny edge of the Glass background and the visualizer behind the player were as tall as the taskbar instead of the player.
- **The title over the buttons.** In a player with a fixed width, turning the visualizer on (or picking a preset that has one, like Neon) could leave the title no room, and a scrolling title then ran over the buttons. The visualizer shows fewer bars there now, and the title stays in its place.
- **The last song's width.** With "Smooth track changes" on, the title and artist kept the width they had for the song before, so a longer title ran into the buttons and a shorter one left a gap.
- A scrolling title gets the right width when the parts of the player are in another order or the cover is off.
- **Lyrics a second early or late.** After a pause or a skip the lyrics could stay up to 2 seconds off until the next song, as small corrections from the media app were ignored. Every correction counts now, and a pause no longer moves them.
- **The better version of the lyrics.** LRCLIB often has several copies of a song, and some are up to 2 seconds off all song long. Where it has word times, which are matched to the sound, the lines go by those now, also without karaoke. Otherwise the copy in the middle is used instead of the first.
- **"No lyrics" for songs that have them.** After a failed or skipped lookup a song could stay without lyrics until Explorer restarted. It's looked up again now.
- **No media after sign-in.** When Windows' media service wasn't up yet or restarted, the player stayed empty. The mod asks again.
- **Turning the mod off or updating it** no longer waits for a slow web request.
- A mini player shortcut that another app holds is tried again every 10 seconds.
- Minimizing the media app works on it alone, also when several of its windows are open (thanks to VitalityV1nT), and no longer waits for an app that hangs.
- A setting changed while the player was being rebuilt could be lost.
- **Less work with the screen off** or while another Windows user is signed in on it.
- **Pasted settings** leave out what opens a program or plays a sound file: "Open when nothing plays", the text widget's program or link, and the custom sound. Set those yourself. A custom sound has to be on a local drive.

### Buttons

- **Up or down.** Moves the player's buttons up or down (Buttons page), for layouts that tuck them under the title.

### Weather

- **Weather from Open-Meteo.** "Weather source" (Widgets, Weather): Windows' Widgets button as before, or Open-Meteo (open-meteo.com, free, no account) for the city or coordinates in "Location". It works with Widgets turned off, or when the Widgets button shows news, and fetches every 20 minutes; only the location is sent. Units follow Windows' region, or pick Celsius or Fahrenheit.
- **Forecast on click.** With Open-Meteo, clicking the weather opens a forecast in the mini player's card, sliding up out of the taskbar like it: the place and when it was updated, the temperature with feels like, high and low, then humidity, wind, UV index, sunrise, sunset and air quality (US AQI, PM2.5, PM10, ozone, NO2), the next 8 hours, and the next 6 days with each day's range on the week's scale. When there's no weather yet, the part shows a dash and the forecast says why (no city typed, location not found, can't reach Open-Meteo).
- **Icon only.** "What it shows" for the weather part: icon, temperature and condition; icon and temperature; or just the icon, with the rest when you hover it.
- **Weather part.** Settings, Widgets: the icon, temperature and condition from the Windows Widgets button as a part of its own, placed anywhere like the other parts, on any monitor, with its own background. Click it to open Widgets. It reads what the Widgets button shows, so nothing goes online; Widgets has to be on in Windows, and the Widgets page has an Open Windows Settings button when it isn't (the mod never changes that Windows setting itself). On a vertical taskbar the icon sits on top and the text turns like the player's.
- **Weather only when nothing plays.** The weather part hides while music plays and comes back when it stops.
- **Weather takes the player's place.** While nothing plays (for 2.5 seconds, so a skip doesn't count), the player hides and the weather shows in its spot; music brings the player back. It uses the player's position and monitor.
- **Widgets when nothing plays.** "Show Widgets when nothing plays" (Windows Buttons page) does the same with Windows' own Widgets button: the player hides when nothing is playing and Widgets comes back in its place. Detached parts stay where they are.
- The weather part keeps the last temperature while Windows' button shows news or a forecast teaser instead, and remembers it across restarts. One older than 2 hours isn't shown. It reads only what the button shows at that moment, not a card the button has put away, which could hold an old temperature.

### Clock

- **Clock part.** Settings, Widgets: the time over the date (17:50 over 26/11) as a part of its own, in Windows' own time and date format, placed anywhere like the other parts. It's drawn like Windows' own clock, read from the taskbar: the same font and size, fixed-width digits, the same spacing and box. Show both, the time only or the date only (one line alone is drawn bigger), with or without the year, left, centered or right, each in its own color and weight. Click it to open the calendar; hover shows the full date.
- Like the weather, it can show only when nothing plays or take the player's place, and has its own monitor, background, corner radius and hover effect.

### Lyrics

- **Hide while paused.** The lyrics go away while the song is paused and come back when it plays (Lyrics card).
- **Fade the ends.** A line too long for the lyrics fades out at its edge instead of ending in "...", and fades while it scrolls even with the title's fades off.
- **Lyrics in: original script or romaji.** When LRCLIB has a song both ways, as for many Japanese songs, pick which one shows. LRCLIB has to have that version; the mod doesn't convert lyrics itself.
- **Arabic and Persian read right to left.** A title, artist or lyrics line in the Arabic script that's too long for its room starts at its right end, where it begins, and scrolls the other way; before, it showed its last words first.
- Lyrics are found for more YouTube videos: a channel name like "JohnNewmanVEVO" or "Rammstein Official" is looked up as the artist without "VEVO" or "Official", and "Artist - Song" titles try the song alone last.
- **Lyrics from LRCLIB.** "Get lyrics from LRCLIB" looks each song up on lrclib.net, a free lyrics site (with permission from Windhawk's owner), only while lyrics are shown somewhere, up to three lookups per song. Only the song's title and artist are sent (in a browser, the tab's media title); turn it off and the mod never goes online for lyrics. Video titles like "Artist - Song (Official Video)" are cleaned up first. A match has to have the same title and, when the player gives one, the same artist, and of those the version closest to the song's length wins, picked again once the song's real length is known (some versions have a longer intro).
- **Lyrics page.** The lyrics have a page of their own after Visualizer, since they are a part of the player like the visualizer: how they show, where they come from, and Placement (in the player or on their own). Overview links to it with the player's other parts; it used to be a card on Widgets.
- **Lyrics part.** Settings, Lyrics: the line being sung, in big text, in the player right after the title, or with "Lyrics on their own" as a part of its own, placed anywhere like the other parts, with its own monitor and background. The old line slides up and out as the new one comes up from below ("Roll to the next line"). It's as wide as the song's widest line, up to "Lyrics width" (120 to 1600 px), sized once a song so the taskbar doesn't shift with every line. A line too long for it scrolls once to its end, timed to get there before the next line, with the title's soft ends; "Scroll the title" off ends it in "..." instead.
- **Hide when there are no lyrics** (on by default): the lyrics part goes away while nothing plays or the song has no synced lyrics, and comes back with the next song that has them, without blinking at every song change. Off, it says why there are none in one dim line.
- **Lyrics text style.** Lyrics page, Text style: color, opacity, font, size, weight, style and character spacing for the line being sung, like the Info's. The line's height and its roll follow the size.
- **Lyrics in the player's order.** Lyrics are a part in "In the player, in this order" (Layout page): drag them anywhere among album art, info, buttons and the visualizer. Until you move them they stay right after the info.
- **Lyrics timing.** Moves the lyrics earlier or later when they don't match the song (Lyrics card).
- **Lyrics margin and offset.** Space left and right of the lyrics part, and a nudge in X and Y without moving anything else (Lyrics card), for spots like "Tray - Left of Hidden icons" where it sat too close.
- **Lyrics in the mini player.** A lyrics button in the mini player's icons shows or hides the lyrics on any layout: beside the player in Full, Poster and Cover (as tall as the player, like Spotify's and Apple Music's lyrics view), under it in the wide ones. The line being sung is bright and kept in view, the rest fade out toward the top and bottom, and a click on a line jumps there. Songs with only plain lyrics show them to scroll through.

### Windows buttons

- **Windows Buttons page** (was Native Widgets). Hide Start, Search, Task View and the weather widget, and in the tray the hidden icons arrow, network/volume/battery, language, the clock and Show desktop. They come back when the switch or the mod is turned off. A hidden button keeps its spot, so a part set next to a hidden Start button still sits right next to the apps.
- **Hide the year on the clock.** The taskbar clock's date without the year (15/11/2026 shows as 15/11), whatever the date format. Windows' date format stays as it is everywhere else.
- Hiding the weather widget no longer stops its weather updates while the weather part is on, and leaves no gap.

### Layout

- **Padding and size for parts on their own.** Each part on its own (album art, info, buttons, visualizer, weather, clock, lyrics) has its own padding around what it shows, and its own width and height, or 0 to fit what it shows as before.
- **Drag to place.** Settings, Layout page: a copy of the taskbar on each monitor with the player and its parts on it. Drag one to a spot and it moves there right away, on any monitor. Drop a part on "In the player" to put it back inside the player, or on "Hidden" to hide it. Double-click a part to move it in or out.
- **A clearer copy of your taskbar.** It shows things in their real order with your parts at set sizes: the player says Name and Artist, lyrics are one note, and the clock and Widgets look like Windows' own. Boxes never overlap, and a part that isn't showing right now still keeps its place.
- **A position for each monitor.** Turn on "A position for each monitor" (Right-click menu page) and moving the player to another monitor from its context menu puts it where it last was on that monitor, position and offset, so it can sit on the left on one and the right on another.
- **Open Windhawk and Move to monitor are context menu items.** They sit in "Items shown" with the others, turned on to start with, so you can turn them off or drag them anywhere in the menu; the separate "Show" switches are gone. Settings is always the last item and can't be turned off. If you had "Open Windhawk" switched off, it stays off.
- **Move to monitor style** (Right-click menu page), the same two choices as Repeat and Shuffle: a pop-out of the monitors with the current one bright, or a one-click toggle that moves the player to the next monitor, round to the first.
- **Corner radius by size.** The corner radius sliders (player and part backgrounds, album art, media buttons) go from 0 to 50%, a share of the shorter side, so 50% is fully round at any size. Values set before stay pixels until you move the slider; in Windhawk, write 25% or 4 (pixels), or four values for each corner. The new default is 10%.
- **Hidden Windows buttons** show in a box of their own under the taskbar copy. Double-click a Windows button on the copy to hide it, and double-click it in the box to show it again.
- **The left corner is a real spot.** With Widgets turned off in Windows (or a button hidden), parts set next to that button go to the start of the taskbar side by side, each taking its own room. Before, they landed on top of each other.

### Animation

- **Animation speed (%).** The mod's own animations, slower or faster (Appearance, Animation).
- **Press light.** A soft glow blooms where you press a player or mini player button and fades, in the icons' color. (After Island Media Controls' feedback lighting.)
- **Menu shadow.** How deep the mini player's shadow is, or none.
- **A shake when the app says no.** Previous, play and next give a short shake (on the taskbar, a detached button row and the mini player) when the app turns the press down, like next at the end of a playlist, instead of looking ignored. Off with Windows' animation effects. (An idea from Island Media Controls by usho, MIT.)
- **Smooth track changes.** On a new song the text fades in and the player glides to its new width instead of jumping (Appearance, Animation; on by default).
- **Morph album art between shapes.** When the cover changes shape (a square cover, then a wide video thumbnail), the new cover fades in first, then the art stretches into its shape, and back the same way. Album Art page, off by default.

### Playback, clicks and album art

- **Buttons shown when unsupported are hidden.** A second button list on the Buttons page, picked and ordered like "Buttons shown". With "Hide unsupported buttons" on, while the app can't use one of your buttons (a video in a browser can't skip tracks), these show instead, say Rewind 5s, Play/Pause and Forward 5s, so the player never ends up with only a play button. Back to the usual buttons as soon as the app can use them all again. Empty, nothing changes.
- **Keyboard shortcut for the mini player.** Mini Player Menu, General: a shortcut like Ctrl+Alt+M opens and closes the menu from anywhere (#106). It needs a modifier, and Windows keeps some shortcuts for itself (Win+W is Widgets').
- **Button alignment.** Auto, Left, Center or Right for the media buttons when their area is wider than they are (Buttons style, #118).
- **Shorter album and title text.** In "Title format" and "Second line format", %album:20% keeps 20 characters and ends with an ellipsis, and %album:clean% drops a trailing "(Deluxe Edition)" or "[Remastered]". Works on %title%, %artist% and %artist_or_album% too (#125).
- **Move to monitor.** With a taskbar on more than one monitor, the right-click menu has "Move to monitor": the player goes there and stays there.
- **Made covers for browsers.** Browsers send a video frame or the site's logo as the cover: this swaps it for a cover made from the song.
- **A cover made from the song.** A new choice for songs without album art: a cover of two colors and soft lights picked from the title and artist, so each song has its own and keeps it, and the album-color features have colors to use. (An idea from Island Media Controls by usho, MIT.)
- **No empty flash between songs.** Apps often send a song's details before its cover: from the same app, the last cover stays through that gap (up to 2.5 s, or as long as it's the same song) and is checked again after it.
- **Scroll to skip.** New mouse wheel action "Skip 5 seconds back or forward" for the player and the album art, and the wheel over the mini player's seek bar does the same (#121, #123).
- **Album art shows** the cover, the icon of the app that plays, or always the stand-in icon (#113, #120).
- **Glass background.** A clear, lightly frosted background with light catching its top edge.
- **Spin like a record.** The album art turns round, with a hole in the middle, and spins slowly while music plays and stops where it is when paused (Album Art page). Only the cover turns: the play/pause icon and the app icon stay still, the outline is round, and the corner radius and morph settings are hidden while it spins.
- **Glow while playing.** An outline in the album's color that softly breathes while music plays.
- **Show only the cover until hovered.** The player sits as just its album cover and widens to show the text and buttons under the pointer, then shrinks back a moment after you move away (Appearance, Animation). Everything but the cover fades out while it's closed, the progress bar included. The album art has to come first in the player.
- **Grow on hover.** The player grows a little under the pointer (Appearance, Animation; 100% = off).
- **Progress bar as a line of the text.** New display mode "In the text, as its own line": the bar sits under the title like a second line, so the title and the bar are centered together. Turn the artist off and the bar takes its place.
- **Progress bar as visualizer.** The player's progress bar can be drawn as bars that move with the music, like the mini player's seek bar: the played part in full color, the rest dimmed, with its own bar height. Click or drag to seek as before.
- **Album gradient progress bar.** The bar runs from the album's first color to its second across its whole length, so the played part changes color as the song goes. Works for the line and the visualizer.
- **Seek bars, your colors.** The progress bar and the mini player's seek bar can be a gradient between two colors of your choice, and as visualizers their unplayed bars take their own color (the progress bar's background color, or the mini player's new "Unplayed color"). The bar the song is in fills smoothly across instead of whole bars switching one at a time, and the number of bars follows the room, so a short title still gets them.
- **Progress bar options.** A taller bar on hover so it's easier to grab, its own background color, "Hide when nothing is playing", and "Only on hover": the bar fades in while you hover the player, ready to drag.
- **Text alignment** for the title and artist: left, center or right (Info page).
- **Upright text on a vertical taskbar.** "Turn the text" (Info, Vertical taskbar) can be turned off for a wide vertical taskbar.
- **Blurred album cover background with the album art off.** It no longer needs the art on the player.
- **A double-click doesn't run the single click too.** New option (Controls) for when a button has both (#115).

### Mini player

- **Lyrics width beside the player.** The lyrics beside the player (Full, Poster, Cover) add their own width to the menu, 380 px unless you change it, so "Menu width" stays the player's: no more squeezed lyrics, or a huge cover once they're off.
- **Scrolling title.** A title too long for the mini player scrolls to its end and back, with the taskbar's "Scroll the title" switch, speed and pause, instead of ending in "...". It runs on the compositor, so nothing ticks while the menu is open.
- **A lyrics button**, see Lyrics above.
- **Buttons for the list and the menu.** Two more icons in the mini player: one shows or hides the list of media sessions, and "..." opens the player's right-click menu. Where the icons sit beside the song (Poster, Tile, Small tile, Bar, Pill and Wave) there's room for four, so Settings and what the visualizer listens to are in the "..." menu there.
- **Menu width and seek bar thickness.** A width for the mini player (0 keeps each layout's own, at least 280) and how thick its seek bar is (0 is Windows' own).
- **Compact layout.** A short card: a small cover next to the title and artist, then the seek bar and buttons (Mini Player Menu, "Mini player layout").
- **More mini player layouts, sorted tall to wide.** Poster: Full with the song on the left, the times under the seek bar and play in a circle. Cover: prev and next beside the cover and play on it. Tile and Small tile: the cover on the left, the song with the icons at its right, the seek bar between its times, prev, play and next (Tile replaces Card; a saved Card opens as Tile). Pill: a rounded pill with a round cover. Wave: no cover, the song over a large waveform seek bar.
- **Mini player transparency for Acrylic and Mica.** A Menu transparency slider (0 is Windows' own look) for the two materials, which had no way to see more through them.
- **Bar layout for the mini player.** One wide row like a music app's player bar: the cover and title on the left, the buttons over the seek bar in the middle, the icons on the right (Mini player menu, Mini player layout).
- **Seek bar as visualizer.** The mini player's seek bar can be drawn as bars that move with the music, the played part in full color and the rest dimmed. Click or drag on it to seek.
- **Visualizer in the mini player.** Bars under the buttons that move with the music. It works even with the player's own visualizer off.
- **Bouncy opening.** The mini player overshoots a little and settles as it opens.
- **Centered over the player.** "Near the media player" now centers the mini player on the player, and near a screen edge moves it in, leaving a little room. Before, it lined up with one end of the player.
- **Seek bar knob switch.** Turn off the round handle and the seek bar is a plain line (Mini player menu).
- Mica and Mica Alt menu backgrounds (#112).
- Option to fold the cover area away when a song has no cover (#122).
- **Visualizer source button** in the icon row: switch the visualizer between the app in the player and everything on the PC. It's remembered.
- Opens away from the taskbar on a vertical or top taskbar ("near the player"), so it stays on the screen.

### New defaults

- A first install puts the player left of the Widgets button, and Windows' own Widgets button and clock left as they are (hiding either is a switch on the Windows Buttons page). The player stays when nothing plays, the mini player opens next to the player, stays open on a click elsewhere and has an album-colored seek bar, and the settings window is Mica with a light blue accent and title bar.
- The "loaded" notice is on by default.

### Settings window

- **Keeps its size.** The window opens at the size you closed it at (maximized too), and never bigger than the screen. Before, it always opened at 1000 x 720 times your scaling, which hung off the edges of smaller screens.
- **Paste settings.** Other, Tools: settings copied with "Copy settings to clipboard", from your PC or shared by someone, go in as edits: only what they name changes (lists and click actions too), names this version doesn't know are skipped, and Save keeps them.
- **Presets.** Ten looks (Default, Minimal, Full player, Glass, Album colors, Waveform, Sunset, Neon, Vinyl and Terminal), each drawn as a small player with the song that's playing. Click one to try it: colors, fonts and what the player shows change, and nothing of the look before stays behind; where the player sits, clicks and lyrics aren't touched. The one in use is marked, "Bring back my look" returns to what you had, and Save keeps it.
- **Readable text on a blurred cover.** The "Blurred album cover" background has an overlay (None, Dark, Light or Auto, with a strength) so very bright or very dark covers don't swallow the text; Auto picks dark or light from the text's color and gets stronger the more the cover fights it. "Solid color under the blur" fills the player with the solid color and mixes the cover over it, so nothing behind the taskbar shows through.
- Corner radius is a slider everywhere (player, detached parts, buttons, album art), so a typo can't bend the shapes.
- **A nicer "loaded" notice.** "Show success notification" is a small card above the middle of the taskbar, drawn like the settings window's cards, with a check mark on the settings accent color. It slides in, fades away by itself, and shows every time the mod loads, even while the player is hidden. Before, it was a message box with an alert sound. Its sound: Windows' notification chime, none, or your own .wav file.
- **Unsaved changes.** Closing the settings window with changes not yet saved asks in a dialog of the window's own look, instead of a Windows message box: Save and close, Discard, or Cancel. Esc cancels, Enter saves.
- **Gradients in every color picker.** Pick Gradient under Fill: a bar from one color to the other with a dot at each end; click a dot and pick its color as usual (presets, spectrum or typed). Text, icons, the progress bar, the seek bar, the visualizer, backgrounds and the clock all draw it; the settings window's own colors, which Windows draws, stay one color. A gradient can have a middle color too ("Add a middle color"). In Windhawk a gradient is written first>second, like 255 0 0>0 0 255, or first>middle>last. This replaces the separate Album gradient, Two colors and Second color rows, the visualizer's Custom gradient mode and the backgrounds' two gradient colors (Gradient keeps its angle and balance), and settings that used them carry over. The unplayed bars of a visualizer seek bar take a gradient too.
- **Examples in the empty boxes.** The settings window's text boxes show what could go in them (an app, a title format, a sound file path) while they're empty, and the sound file box is full width.
- **A clearer color picker.** On the left: the color square with a darker/lighter bar standing beside it (click, drag or scroll it), then Fill (Solid or Gradient) and the gradient's editor: the gradient itself on a thin bar, like a slider, with a handle on it for each color; click one to change it. A "+" on the bar between the two handles adds a middle color, and the "x" that shows on the middle handle under the pointer takes it out. On the right: Applies to (both themes, light or dark), the album's five colors with Middle in the middle, Other (album, the Windows accent, settings, white, black; gradients are made with Fill) and Custom color: the color written "255, 128, 0" (special ones too, like Album right, as what they are right now) with its hex code beside it; type into either, in any form. The accent's lighter and darker shades are no longer presets; ones already set keep working. The dot by the typed color now follows what you pick. Applies to and Fill are switches: the green pill slides to what you pick. The square fills its side beside a wider darker/lighter bar, and the two boxes are tagged RGB and HEX.
- **Album colors from five spots.** Every color picker's Album row offers the cover's color in its middle and along its top, bottom, left and right, each the strongest color in that part of the cover. The main album color sits under Other.
- **Reorganised.** The sidebar is grouped (Player, Extras, Windows taskbar, This mod) and starts on a new **Overview** page with every part's switch (the lyrics with the player's parts) and a way to its page. Each part's page opens with its **Placement** (on its own: where, which monitor, what background), which used to sit on Layout. The progress bar has a page of its own.
- **Find a setting.** A search box above the pages lists every matching setting under its page and card, ready to change.
- **Windows buttons as chips.** Start, Search, Task View, Widgets and the tray items are tiles: lit is shown, with Shown or Hidden in words.
- The order of the parts in the player is a list you drag, each with its switch, instead of four 1-4 boxes.
- Sizes and speeds with a fixed range are sliders; band sensitivity, fallback texts and Debug fold away until opened.
- Window material: Blurred album cover, or a color of your own (with transparency; the window turns light or dark to suit it).
- Scrolling text fades in and out at the edges, with its own switch and width.
- The visualizer's "Listen to" is a choice now (the app in the player, or everything on the PC), and its power options sit in a Performance card.
- **Colors in any form.** Every color takes `54 191 255`, `54, 191, 255`, `rgb(54, 191, 255)`, `#36BFFF`, `36BFFF`, `0x36BFFF` or `#3BF`, in the settings window and in Windhawk.

### Visualizer

- **The progress bar's visualizer, your way.** Bar width, gap, roundness, where the bars grow from (middle, bottom or top) and sensitivity, on the Progress bar page. The defaults are the look it had; the width is now the bars' real width on a wide player too.
- **Dots and Blocks.** Two more visualizer styles next to Bars and Line: a column of round dots or small squares per bar, lit from the anchor like an LED meter, the rest faint. Every color mode works on them, and a frame only touches the cells that switch on or off.
- **Song progress color mode.** The bars fill with color 1 from the left as the song plays; the part still to come is in color 2.

### Lighter on CPU, GPU and battery

- **Visualizer frame rate.** 60, 30 or 15 fps. Lower rates redraw the bars less often.
- **Visualizer on battery.** Keep running, pause while Windows' battery saver is on (the default), or pause whenever on battery. Paused, the bars rest and the mod stops listening to the audio.
- With the screen off, the visualizer, the scrolling text and the progress updates stop, and start again when it comes back.
- "Hide in fullscreen" reacts within half a second of a game going fullscreen or leaving it. Before, it waited for the next change in the music, so the visualizer kept running under the game.
- Scrolling text no longer ticks 60 times a second while it holds still at an end, or while the player is hidden.
- The visualizer's audio thread sleeps while there is no sound.
- While paused, the progress bar asks for the position every 3 seconds instead of every second.
- Album colors and the blurred background decode a smaller copy of the cover.

### When Windows changes

- **No more crash loops.** If Explorer closes within 30 seconds of the mod starting, twice in a row, the mod stays off and says so. Turn it off and on in Windhawk to try again; an update of the mod or of Windows tries again by itself.
- **It says why it isn't there.** When Windhawk doesn't have the files for a new Windows version yet, or the mod can't reach the taskbar on it, a message says what to do, once per version, in your language. Before, only the log said so.
- The mod checks that what it finds in the taskbar's memory is what it expects before using it. A Windows update that moved it could crash Explorer.
- A Windows update that only changes the taskbars on other monitors no longer stops the mod on the main one.
- "Report a bug" lists the taskbar parts that weren't found (with "Include recent errors" ticked), so a Windows change is quicker to fix.

### Fixes

- **Missing album covers.** When a song's details came before its cover, or the cover couldn't be read, it often stayed missing until the next song. The mod now looks again, up to four times in 23 seconds, and keeps the last cover for the first moments instead of flashing the empty one.
- The cover no longer blinks between songs with the same cover, like the songs of an album.
- "Made covers for browsers" works in Firefox too.
- Lyrics follow the song with the progress bar, the time and the mini player off: a skip or a repeat was only noticed with one of them on. The visualizer's song progress colors too.
- A song on repeat starts over in the progress bar and the time as well, like in the mini player.
- Lyrics that couldn't be looked up (offline, or just out of sleep) are tried again, up to three times, instead of staying empty for the whole song.
- Online weather: a city changed while the last one was still loading kept the old city's weather for 20 minutes, and switching the source away and back left it empty for as long.
- The mini player opens on the song's current time, not on the last one the app sent.
- After Explorer rebuilds the taskbar, the mod no longer holds on to the old progress bar and time text.
- Lyrics with "Album color" (or a gradient ending in it) stayed the Windows accent color: they now repaint once the cover's colors are worked out, like the title.
- Lyrics stopped after a YouTube video on repeat started over. The restart is now seen, and the lyrics follow it.
- **"Left/Right of Search" on build 26300.** There the tray sits in the taskbar's app list like Search does, and the player went next to the tray instead of Search. Search is now told apart from the tray, and hiding Search can no longer hide the tray.
- **Safer unload and update.** The song-change glide, the album art morph, the peek animation, the mini player's close slide, and the settle and hover timers are stopped before the mod's code is removed, so turning the mod off or updating it while a song changes can't crash Explorer. Part of the taskbar can be rebuilt under the player without leaving a stale layout handler behind, and nothing is attached to Windows' own weather picture any more.
- Windows' own buttons you hide (Start, Search, hidden icons arrow, language, Show desktop and the rest) come back exactly as they were, and a button Windows keeps collapsed on its own (the hidden icons arrow with nothing hidden, Show desktop with its corner option off) stays collapsed when the switch is turned off.
- Turning lyrics off while a song's lookup is still waiting cancels the request. A reply from lrclib.net made of nothing but nested brackets is refused instead of overflowing a stack.
- The app's icon as album art ("Album art shows: the app's icon") no longer comes out with red and blue swapped when Windows' large icon isn't available.
- With a taskbar theme that moves or narrows the taskbar (Windows 11 Taskbar Styler), the player no longer flashes to the screen's left edge and back when it changes width, like the visualizer hiding on pause. A sudden leap the width change doesn't explain is held and checked again, and only taken if it's still wanted a second later.
- The color picker has the Windows accent row back: the accent with its three darker and three lighter shades.
- The color picker's "Settings" preset is now **Custom**: a color of your own that stays put. Click Custom, then change the color, and Custom changes with it; picking another color leaves it alone. ("Settings" followed the settings window's accent, so it changed whenever that did.)
- The mini player's visualizer starts moving again after a settings save while it's open (it stayed flat until reopened).
- The keyboard shortcut for the mini player follows a change made in the settings window right away, not only after a restart.
- The weather takes the temperature only from a short reading like "18°" or "-3 °C", not from a headline on the Widgets button that mentions one.
- Pasting a shorter list of click actions over a longer one no longer leaves the old extra actions active.
- The mini player's bars stop listening to the audio while "On battery" or a turned-off screen pauses the visualizer, not only stop drawing.
- The bar visualizers (mini player and seek bar) rest once they've settled while nothing plays, and the seek bar works its colors out twice a second instead of every frame.
- Buttons on the mini player, the player and the settings tiles no longer keep themselves alive after they're gone, the settings window reads its own look and language without racing a save from Windhawk's page, and a settings window that fails to open shows its error instead of closing it at once.
- The mod no longer loads into the extra explorer.exe Windows runs for folder windows with "Launch folder windows in a separate process" on. That process has no taskbar.
- Removed settings left over from the alpha that did nothing (blur amount, smooth art shape, show the weather condition).
- Paste settings reads `true` and `false` right (a pasted `false` turned a switch on), and the clipboard text can no longer be read past its end.
- **Taskbar positions on Windows 11 26H2.** Build 26300 made the taskbar frame the XAML root itself instead of a child of it, and the mod only looked below the root for it: the player could end up at the far right of the tray whatever position was picked. The root counts now (#124, #126, #128, #111, PR #127).
- The visualizer comes back on its own after an audio device goes away and returns (Bluetooth headphones), also with a specific audio device chosen: it opens the capture again when music plays and nothing is heard (#101).
- The mini player's list of media sessions stayed away while one media app didn't answer, for 10 seconds or more per app. All apps are asked at once now, names show before covers, and what the player shows is always in the list. Turning the list on also works with the mini player open.
- Mini player settings that only worked in some layouts: "Show media sessions list" now shows the list under Bar, Tile, Small tile, Pill and Wave too, "Show icon tray" shows the icons on the Pill (it had none), and "Hide the cover area without a cover" no longer brings the cover back on Wave, which never shows one.
- The visualizer behind the player could stick out past the player's right edge at some bar widths (7 at 125% scaling, for one). Windows rounds each bar to whole screen pixels, so the bars came out wider than the width times the count plus gaps the fit was worked out from; it now fits what Windows measured.
- Hiding Search could take the tray's icons with it on some Windows builds, where an element of the tray shares Search's class. A Search that sits inside the tray is left alone.
- Skipping to the next song: the player shows the new title and artist as soon as the app reports them, and the cover when it's read. They used to wait for the cover and its colors, which some apps take seconds to hand over.
- Settings exported or copied from the settings window list each section and group once, so they paste into Windhawk's YAML editor; it refused them with "duplicated mapping key" when a group showed up twice.
- A player next to a Windows button could jump on a song change and stay out of place until clicked. Its place is now worked out from the button's layout, not where it's drawn, and looked at again shortly after anything moves, also after the safety stop that freezes a layout fighting itself.
- "Tray -" positions find the tray on a build that renames it, from the clock, Show desktop or quick settings button inside it, instead of leaving the part out.
- When Explorer rebuilds part of the taskbar under the player (an update, a theme, the tray restarting), the player and its parts are put back within a few seconds instead of staying gone until a restart.
- Monitors are numbered 1, 2... by their place, as the setting stores them. They used Windows' device number, which can be anything (one showed as 6).
- "Taskbar -" positions stuck at the tray's right end on some new Windows builds: the taskbar's frame is now found by name as well as by type and deeper down, then by the grid around its buttons, then by any RootGrid, instead of giving up after six levels.
- Weather part: with Windows' Widgets button hidden by the mod, it stopped updating and went away after 2 hours. The reader skipped the see-through button the mod hides Widgets with, which still holds the live weather.
- Weather part: it shows Windows' own weather picture (on the main taskbar) instead of a sun whatever the weather, and never an old picture once the weather changes.
- Settings window: the folded cards (Debug, fallback texts, band sensitivity) open from a row with a small chevron button, like every other card that opens, instead of a full-width button with its own gray hover box.
- A song change could leave a player placed next to a Windows button stuck behind or in front of the icons until you touched it. The width glide counted as a layout that never settles, which stopped the player from following the button for good.
- "Taskbar -" positions on Windows builds that wrap the taskbar's frame in another container: the frame is searched a few levels down. Before, the player fell back to the tray's far right without a word; if it still can't be found, the log now says so.
- The right-click menu opens while the mini player is open, also with "Keep menu open on click-outside". It used to do nothing until the mini player was closed.
- Hovering the player or a part shows the same border as Windows' own taskbar buttons (dark theme), read from the taskbar: the brighter line along the top, not the bottom.
- "Show the year" off no longer leaves a slash on Windows' clock (26/11/ is 26/11): Windows' date text has invisible direction marks, which were taken for the separator.
- The soft edges on scrolling text work with emoji and other scripts (Japanese, Chinese, Korean...) in the title. Part of the text used to vanish while it scrolled.
- The mini player's background and icon row reach the card's edges in every layout, whatever padding it uses.
- An app picked by hand (the session list, or "Switch media app") stays picked until it has played and stopped, or closes. The player used to jump back when another app started.
- With "Auto-switch to active media session" off, the player stays on its app when other media apps open or close. It used to lose it every time the list of apps changed.
- Switching Windows between light and dark reaches the detached parts too, also with the main player off. A Mica part used to stay light under white text.
- With the info and buttons moved out into parts of their own, the player is just as wide as the cover plus its usual padding. It used to keep the minimum width meant for its text, an empty stretch beside the cover.
- Hovering a part with a Mica, Glass, Acrylic or gradient background no longer swaps it for a flat hover color: Mica gets a lighter or darker shade of itself, the others keep their look and show the hover outline.
- Acrylic and Glass on the player and the detached parts blur what's behind the taskbar. Mica and Mica Alt show Windows' blurred wallpaper (so they're plain on a black one), and a plain color with Windows' "Transparency effects" off.
- Acrylic has two settings that don't touch each other: "Acrylic tint opacity" (how much color) and the new "Acrylic strength" (how frosted). "Background opacity" fades Acrylic, Mica and Glass, and these sliders show whenever the player or a detached part uses them.
- A detached part with a blurred-cover background no longer shows the blur taller than its frame.
- A fully round album cover (or the spinning record) has no outline, and the gray stand-in behind the cover no longer peeks out around its edge.
- Settings window: text on the accent color (Save, a colored title bar's buttons) picks black or white by real contrast; light accents like green used to get white text that was hard to read. An expanding card's rows line their controls up under its switch, and page and section names are in sentence case like Windows' Settings.
- Changing songs or apps quickly could put the old song, cover or app back in the player: a slow fetch for the old one finished last and overwrote the new one. Older fetches, and ones for an app the player has moved away from, are now dropped.
- The cover's colors are worked out off the taskbar's thread, so a big cover (some players send multi-megabyte PNGs) no longer holds the taskbar up for a moment on every song change.
- Settings are saved to a second copy and switched over only once it's fully written, so a save that fails halfway can't leave them half old, half new.
- "Switch media app" with only one app playing no longer stops the player from following the next app that starts.
- A light/dark theme switch that happened while settings were being applied could go unnoticed until the mod reloaded.
- With music playing but no sound (a muted app), the visualizer looks for another audio output less and less often (up to once a minute) instead of every 6 seconds.
- With "Spin like a record" and "Show only the cover until hovered" both on, the player could open empty or stay open after the pointer left, and the record could stop turning after changing a setting.
- A progress bar set to "Below info text" is as long as the info area and lined up under it, instead of spanning the wider column the info sits in.
- The visualizer works with audio routers like Elgato Wave Link and Voicemeeter, which give each app its own output: it looks at every output device, and "Everything on the PC" listens to the one the music is actually on (the player's app's, or the loudest), looking again if it goes quiet while music plays. Before, it only listened to Windows' default output.
- The blurred album cover background is a smooth wash instead of a grainy blur of the cover. It keeps the cover's own brightness; Blur overlay darkens or lightens it when you want that.
- The progress bar is easier to grab: the area you can click or drag is 22 px tall (more with "Height on hover"), and at the player's edge it reaches inward instead of off the taskbar.
- The player no longer shoots out and back when the song changes: apps that clear the title for a moment between songs (Spotify) keep the last song's text through the gap, the smooth position animation pauses for the change, and the width glide lands exactly on the new width.
- A part placed next to a Windows button no longer slides back and forth when the song or app changes.
- On a vertical taskbar, hidden Windows buttons no longer leave a gap their height tall.
- A mini player kept open ("Keep mini player menu open") closes properly when the taskbar moves to another edge, instead of staying on screen broken.
- The visualizer finds more apps when listening only to the app in the player: when no process carries the app's name, it goes by the app's own sound stream, and when it still can't tell, it listens to everything instead of nothing.
- The progress bar no longer disappears when it's set under a part that is hidden; it spans the player instead (#117).
- A seek the app refuses no longer moves the progress bar as if it had worked (#116).
- "Open media app" brings the app up when it sits in the tray (Spotify, AIMP) (#114).
- "Hide native Widgets button" works again, and the mod only hooks the Widgets button while it's on.
- "Hide when no media" hides the player 2.5 seconds after the media goes away. Before, it never hid while an app kept its session open.
- With the player off on every monitor, detached parts still update.
- Mini player: clicking a session in the list switches to the right one after the list changes. It opens on the monitor you clicked on, and the seek bar doesn't stay stuck after closing mid-drag.
- Layout page: double-clicks work on the first try.
- Explorer could crash on the next mouse move after the mod was updated or turned off, if a copy of the player had been left on a taskbar. Unloading now clears anything of the mod's from every taskbar, and there is never a second player.
- A media app that took more than a twentieth of a second to answer was treated as an error, so its album art or song details could go missing, and play, skip, repeat or shuffle might not update. This was also in 1.7.0. Slow apps are now waited for, and one that doesn't answer for 10 seconds is given up on.
- A part moved between panels can't leave an old copy of itself on the taskbar.
- Layout page: the player can be dropped on either side of a part that shares its spot (before, it was always pushed to the far side of it), and the spot dots move with the boxes while you drag.
- Turning the mod off or updating it while the mini player's bars were moving, or just after a part moved or the pointer left a grown player, could crash Explorer. Those timers now stop first.
- The bar-style seek bar no longer redraws while it's hidden, and follows "On battery" like the visualizer.
- Settings window: Placement mode shows the real default, and Animation speed and Lyrics timing go as far as the mod accepts.
- Settings window: color pickers open again, colors with a light and a dark half use the right half, and reopening the window after closing it without saving no longer crashes Explorer.
- Scrolling the volume moves it once per notch instead of twice.
- A vertical taskbar on another monitor no longer changes how the main player is laid out.
- Two quick session changes can't attach the player to the same session twice.
- The app icon refresh after switching sessions finishes properly.
- Settings from 1.6 with "vizPosition" in them save again.

## 1.7

### The big ones

- **Its own settings window.** Right-click the player and pick Settings. It's built in the Windows 11 style with Mica, sorted into pages, and changes show on the player while you make them. It comes in 15 languages and follows your Windows language by default.
- **Settings live in the mod now.** The first time 1.7 runs, it copies everything from Windhawk's settings page, so you don't lose anything. Save keeps your changes, and closing only warns you if something really differs from what's saved.
- **Move any part of the player.** Album art, track info, buttons and the visualizer can each be detached and placed somewhere else on the taskbar or tray, with their own background and monitor.
- **Progress bar.** It can sit under any part of the player or the whole thing, on its own line or drawn on top. Click or drag it to seek.
- **Vertical taskbars.** If yours is docked left or right, the text and album art turn to read along it and the buttons stack up.
- **Monitor buttons.** Pick a monitor by clicking its button, numbered like Windows. Click the selected one again to hide the player. Monitors that aren't connected stay gray and become available when you plug them in.

### Visualizer

- "Only listen to the app in the player", on by default, so a Discord call or a game won't move the bars (Windows 11). (#93, #85)
- New: it can fill the background behind the whole player.
- New: Line style, and a Micro version that fits next to the artist text. (#16)
- Pick which audio device it listens to, including recording devices. (#17, #50)
- Hide it when nothing is playing. (#14)
- Tune each of the 7 frequency bands.

### Player and layout

- Set the order of album art, text, buttons and visualizer. (#32)
- "Media player offset" moves the player without making the taskbar wider, which helps with floating Taskbar Styler themes. (#88)
- Reorder the media buttons and right-click menu items.
- Hide the whole player while paused, after a delay you choose. (#14)
- Hide the Windows Widgets button.

### Text

- Show the album name instead of the artist, or only when there's no cover. (#38)
- Custom text formats with `%title%`, `%artist%`, `%album%` and `%artist_or_album%`. (#38)
- Show the playback time (like 2:02/4:24) instead of the artist.
- Hide the text when nothing is playing.

### Clicks and apps

- Choose an app to open when you click the player with nothing playing. (#23)
- New click actions: minimize, open or minimize, and close the media app. (#53)
- "Only show these apps" mode, and the app filter moved out of Debug into Behaviour. (#64)

### Mini player

- Seek bar, with its own color. (#62)
- Background options: Acrylic, solid color, album colors gradient or blurred cover. (#48)
- Corner radius setting, and the bottom icon row can be turned off. (#84)

### Settings window extras

- Choose the window's background: Mica, Mica Alt, Acrylic or Acrylic Thin. Acrylic shows what's behind the window, so it works with live wallpapers that Mica can't see, and has its own transparency and blur sliders.
- The title bar can match the window, stay as Windows draws it, or take any color.
- The page fades at its top and bottom edges while you scroll.
- Any color can follow the album, including the window's own accent, which fades to the new color when the song changes.
- Report a bug from inside the window: it copies a report with your mod and Windows versions, plus recent errors and your settings if you tick them, and opens the mod's Discord so you can paste it in bug-reports. The mod sends nothing itself.
- Reset to Windhawk's settings, in Other.
- An Animations switch, which also follows Windows' own setting.

### Fixes

**Windows updates**
- Works again after the updates that changed the system tray and the September taskbar update. (#69, #78, #79, #83, #89, #91)
- If the button the player sits next to doesn't exist on your build, the player goes to the start of the tray instead of disappearing.
- The player no longer vanishes when Do Not Disturb is on.

**Startup and stability**
- If the player doesn't make it onto the taskbar at startup, the mod tries again. (#67, #68, #73, #82)
- Media keys keep working after an Explorer restart. (#52)
- The player corrects itself if it ends up on the wrong side of its tray button.
- Security report: fixes for callback handling, the shell32 and windhawk.exe lookups, image handling and unloading. (#71)
- Turning the mod off or updating it waits for everything it started, so Explorer no longer crashes or hangs then, or when signing out.
- Moving the player to another spot no longer leaves a gap or an extra tray column behind.
- Scrolling text stops using CPU when the title and artist fit.
- Uses fewer threads and wakes up less often in the background: the progress bar, app volume scrolling and the monitor and tray checks.

**Which app it follows**
- The player stays on the app that's playing instead of a paused one. (#22)
- It no longer flashes another app when tracks change. (#34)
- Ignored apps stay out of session switching, and the ignore list also matches the browser's exe. (#66, #70, #77)

**Album art and colors**
- Covers up to 24 MB show up. (#81)
- Old art no longer stays when a browser track has none. (#33)
- The Album color works on the progress bar, the visualizer and everything else, including with album art turned off.
- With no album art, dynamic visualizer colors go back to your normal color. (#58)
- Solid backgrounds survive switching between light and dark. (#57)

**Visualizer**
- Keeps reacting when you switch the player to another app, like Clipchamp, Firefox or Snipping Tool.
- Much lower GPU use when nothing is playing. (#41)

**Monitors**
- Text scrolling and the visualizer keep working after the player moves to another monitor.

**Input and placement**
- Pause works reliably in Zen browser. (#26)
- Right and middle double-click actions fire again.
- "Hide when no media" no longer keeps taking up space. (#14)
- Fixed the gap with "Right of Widgets", and the player going under the icons with Taskbar Styler "Borderless". (#74)
- Minimize and close only ever act on the media app's own window, never one from a similarly named app.
- "Open Windhawk" finds Windhawk wherever it is, portable installs included.

### Not in this version

- Showing the player on several monitors at the same time is still planned. (#15, #90)

### Thanks

- Net-zen for the StackPanel tray patch (#87), and nogaemer for finding the 26H2 taskbar root (#127).
- Our [testers community](https://discord.gg/vdSrFVMY6J): everyone who reported bugs and tested the alphas. We wouldn't be here without you.
