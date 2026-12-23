# Tic Tac Toe

## Description

This is a Tic tac toe game with sounds and many more features.

## Features

* Sounds and music.
* Decent art.
* Score tracking.
* Play button.
* Usage of flags to change.
* Ability to control music by m key up and down key and right and left key.
* Limited time to think.
* ability to save score using ctrl + b.

## Flags

* Use **"-score="** and with a space give a number between 1-99 this will set the **max score** to **win**.
* Use **"-time="** and with a space a number between 10-99 this will set the **max time** for a **user**.
* Use **"-sound="** and with a space either on or off to **turn on or off** all **sounds**.
* Use **"-quick"** this will **remove** the **5 sec delay** after a player wins ties or loses.

## How to install

* Download appimage from release or terminal by:

```bash
wget "https://github.com/SREEKEDHARNATH/Tic-Tac-Toe/releases/download/v1.0/Tic-Tac-Toe-x86_64.AppImage"
```

* Chmod it

```bash
chmod +x Tic-Tac-Toe-x86_64.AppImage
```

* Run it

```bash
./Tic-Tac-Toe-x86_64.AppImage
```

* Clean up

```bash
rm Tic-Tac-Toe-x86_64.AppImage
```

## How to build from source

Make sure you have **git** and **cmake installed**.

* Clone repo

```bash
git clone "https://github.com/SREEKEDHARNATH/Tic-Tac-Toe"
```

* Go into it.

```bash
cd Tic-Tac-Toe
```

* Make the build folder

```bash
mkdir build
```

* Init cmake

```bash
cmake -B build
```

* Compile

```bash
cmake --build build
```

* Go to build folder

```bash
cd build
```

* Run it

```bash
./p
```

## Tech Stack

* Language:- C++
* Framework:- SDL2
* Build system:- cmake

## To Do

Make an ai opponent and maybe introduce networking?.

## How to control volume

* Press **m** to **mute** or **unmute** the **whole music** and **sound effects**.
* Press **up** to **increase volume** by **5** and **down** to **decrease volume** by **down**.
* Press **right** to **skip 10 secs forward** and press **left** to **skip 10 secs backward**.

## How to save the scores

Press **ctrl + s** it will **make** a **file** called **save.txt** and add a line it will **not be truncated**.

## Ai Declaration

Only on the getenv and usage of std filesystem.

## Credits

Sound Effect by [KRNBEATZ](https://pixabay.com/users/krnbeatz-52298700/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=584217)
from [Pixabay](https://pixabay.com//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=584217).

Sound Effect by [Alphix](https://pixabay.com/users/alphix-52619918/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=417465)
from [Pixabay](https://pixabay.com//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=417465).

Music by [AtlasAudio](https://pixabay.com/users/atlasaudio-54514918/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=645987)
from [Pixabay](https://pixabay.com/music//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=645987).

Sound Effect by [ksjsbwuil](https://pixabay.com/users/ksjsbwuil-50402086/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=513897)
from [Pixabay](https://pixabay.com//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=513897).

Sound Effect by [EAGLEAXLE](https://pixabay.com/users/eaglaxle-53749042/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=530766)
from [Pixabay](https://pixabay.com//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=530766).
