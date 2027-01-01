# TT DOOM

TT DOOM is a port of DOOM for the SoC's in Tiny Tapeout.

Supported SoC's:
* Imp SoC (TTSKY26d)
* TinyQV Asteroids (TTSKY25a)

## Imp SoC

The Imp SoC was made specifically with the purpose of running DOOM on as small an area as possible.

The CPU is the QERV RISC-V CPU. Supported instruction set is RV32EZicsr. Is also has a custom 16-bit multiplication instruction, but it does not work.

Graphics is 128x96 in RGB222, though compressed with a Color Cell Compression algorithm.

Audio is PC speaker.

Input unfortunately does not work.

![TT-Doom for Imp SoC](docs/tt-doom-imp2.png)

![TT-Doom for Imp SoC](docs/tt-doom-imp2.png)

### Optimization history

| Commit     | Demo 1 | Demo 2 | Demo 3 | Description                                                          |
|------------|-------:|-------:|-------:|----------------------------------------------------------------------|
| `a71bb6f3` |  0.150 |  0.147 |  0.148 | Reference with no optimization at all                                |
| `10691adf` |  0.279 |  0.268 |  0.269 | Use DOOM palette direcly, bypassing DOOM generic RGB conversion      |
| `6a765002` |  0.353 |  0.360 |  0.343 | Optimization of video encoding using looktables and a fast path      |
| `4d12516e` |  0.394 |  0.402 |  0.392 | Optimized version of `FixedMul`                                      |
| `b1629cc1` |  0.415 |  0.421 |  0.408 | Optimized version of `__mulsi3`                                      |
| `07cd14ad` |  0.455 |  0.461 |  0.447 | No global variables in draw loops                                    |
| `bea0501b` |  0.511 |  0.522 |  0.506 | Do not render invisible columns                                      |
| `afca50e8` |  0.524 |  0.534 |  0.519 | Faster memcpy/mmeset                                                 |
| `e329a7a4` |  0.539 |  0.547 |  0.532 | Skip invisible columns in `R_DrawMaskedColumn` and `R_DrawVisSprite` |
| `b0b649c7` |  0.542 |  0.551 |  0.535 | Skip range checks                                                    |
| `e1d72da8` |  0.570 |  0.576 |  0.559 | Removed global from `R_DrawSpan` loop                                |
| `fd83f2a6` |  0.661 |  0.666 |  0.634 | Skip rendering span on invisible lines                               |
| `736f4c6e` |  0.706 |  0.712 |  0.678 | Process 8 bits/loop in FixedMul                                      |
| `00fc0503` |  1.037 |  1.029 |  0.981 | Refactored to make entire engine run at reduced resolution           |

## Asteroids SoC

The Asteroids SoC is a crowd sourced RISC-V SoC on the Tiny Tapeout TTSKY25a.

The CPU is the TinyQV RISV-C CPU. Supported instruction set is RV32ECZicsrZcbZicond. It also has a 32x16-bit multiplication and dual and quad word load and stores.

The Graphics is using the VGA Graphics peripheral by Mike Bell, running at 256x192 in 2-bit gray scale.

Audio is using the PWL Synth peripheral by Tovio Henningsson.

Inputs is using the Gamepad Pmod peripheral by Mike Bell.

Current frame rate is approximately 1.25 fps in "high" resolution mode.

![TT-Doom for Asteroids SoC](docs/tt-doom-asteroids1.png)

![TT-Doom for Asteroids SoC](docs/tt-doom-asteroids2.png)


