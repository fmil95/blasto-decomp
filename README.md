# Blasto Decompile 

![image](https://i.imgur.com/kvp435W.png)

## About

This is a decompilation of SCE's sleek gun-toting, chick-loving space protagonist game voiced by Phil Hartman, Blasto. Released in 1998 for the PlayStation, Blasto was met with a lukewarm critical reception, with praises to the game's look and sound, as well as lack of loading times on a CD-based console, but citing issues with the game's controls and difficulty, which seemed a bit too hard for players at the time.

With the passing of years, it became known as Phil Hartman's last (and only) voice acting role for a video game character outside of The Simpsons, as Phil tragically passed away one month after Blasto came out in the US, and many fans though acknowledging its faults still look at it with some fondness due to its ambition and originality, wondering what could have been if the game had a sequel to deliver a more carefully refined experience.

The purpose of this decompilation, then, is to port the game to modern hardware and create an enhanced version of Blasto with improved controls and a better gauged difficulty. Drop a star if you're interested.

-Frozen Burnside (proud owner of [a copy of the Official Strategy Guide](https://www.youtube.com/watch?v=YmFGoMfDLzo) signed by two developers from the original team)

*"Have no fear, Blasto is here!"*

## Progress

[![Build Status]][actions] [![Code Progress]][progress] [![Functions Progress]][progress] [![Data Progress]][progress] 

The game code spans across six binaries (one executable and five overlays):

[Build Status]: https://github.com/fmil95/blasto-decomp/actions/workflows/progress_report.yml/badge.svg
[actions]: https://github.com/fmil95/blasto-decomp/actions/workflows/progress_report.yml
[Code Progress]: https://fmil95.github.io/blasto-decomp/badges/all_code.svg
[Functions Progress]: https://fmil95.github.io/blasto-decomp/badges/all_functions.svg
[Data Progress]: https://fmil95.github.io/blasto-decomp/badges/all_data.svg
[progress]: https://fmil95.github.io/blasto-decomp/

| Executable | Purpose | Status |
|------------|---------|--------|
| SCUS_944.12 | Bootstrapped PS-EXE | ![code](https://fmil95.github.io/blasto-decomp/badges/scus_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/scus_functions.svg) |
| BOOTUP.EXE | Identical to SCUS_944.12 | ![code](https://fmil95.github.io/blasto-decomp/badges/bootup_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/bootup_functions.svg) |
| INIT2.EXE | Dongle checker | ![code](https://fmil95.github.io/blasto-decomp/badges/init2_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/init2_functions.svg) |
| FRONTEND.EXE | Startup routine | ![code](https://fmil95.github.io/blasto-decomp/badges/frontend_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/frontend_functions.svg) |
| BLASTO.EXE | 3D engine and gameplay logic | ![code](https://fmil95.github.io/blasto-decomp/badges/blasto_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/blasto_functions.svg) |
| BABES.EXE | Nearly identical to BLASTO.EXE* | ![code](https://fmil95.github.io/blasto-decomp/badges/babes_code.svg) ![functions](https://fmil95.github.io/blasto-decomp/badges/babes_functions.svg) |

*BABES.EXE only removes some debug code from its main loop.

## Setup

> [!IMPORTANT]
This process only works for **Linux**. If you're under **Windows**, you can use WSL.

You must clone the repo first:
```bash
git clone --recursive https://github.com/fmil95/blasto-decomp.git
```

After cloning, place the following list of binaries (which you must provide from your own dump of the game) into the `disks/us` folder of the project:
```
BABES.EXE
BLASTO.EXE
BOOTUP.EXE
FRONTEND.EXE
INIT2.EXE
SCUS_944.12
```

Once copying the files, run `pip install -r requirements.txt` to install the required tools and then `python configure.py` to split the ROMs. Right after, place your own copy of the **PsyQ SDK 4.1** (which contains the libs and compiler) in the `include/psyq` folder and run `ninja` to build the decomp. 

If the steps outlined above have been properly done, you should see the following output in your terminal:
```bash
Comparing build output with the original executables:
  OK    SCUS_944.12   matches the original  (sha1 0ca5692932da0e10526a0dd7b45a711a84cf712a)
  OK    BOOTUP.EXE    matches the original  (sha1 e11b3c62ae2110a87fde5d7f884e6be665e02456)
  OK    INIT2.EXE     matches the original  (sha1 f9f069d9b139489ee5eb706c42dce7f38a4ad1de)
  OK    FRONTEND.EXE  matches the original  (sha1 ebbc721aae331ea46bd6731e1e0a403010e4f4ee)
  OK    BLASTO.EXE    matches the original  (sha1 9963ac0d4bc92324a068706cfe84c4ff272a5955)
  OK    BABES.EXE     matches the original  (sha1 cd5f62861c57b47af5e40c4a269a6db81845ca1c)
MATCH: all 6 executables match the originals byte-for-byte.
```

## Contact

<img src="https://i.imgur.com/TDIwKMA.png"/> 

For more discussion, join my Discord server which has a dedicated **#blasto-decomp** channel to talk exclusively about this project:

[![Join the Discord](https://dcbadge.limes.pink/api/server/https://discord.gg/NBFRhENhhj)](https://discord.gg/NBFRhENhhj)
