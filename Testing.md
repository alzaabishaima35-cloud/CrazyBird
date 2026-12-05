# Crazy Bird Challenge - Testing Report

Testing Environment: macOS, Apple M2, Raylib 6.2.

## Stage 1 Testing

| ID | Test | Expected Result | Status |
|---|---|---|---|
| F1 | Drag and release | Bird launches | Pass |
| F2 | Gravity | Curved flight | Pass |
| F3 | Object collision | Object disappears | Pass |
| F4 | Three attempts | Attempts decrease | Pass |
| F5 | Block collision | Add 10 points | Pass |
| F5 | Target collision | Add 100 points | Pass |
| F5 | Destroy all targets | YOU WIN | Pass |
| F5 | No attempts remaining | GAME OVER | Pass |
| F6 | Enter and restart | Start and reset game | Pass |
| F6 | Pause and resume | Freeze and resume game | Pass |
| F6 | Escape | Close game | Pass |

## Stage 2 Testing

| Test | Expected Result | Status |
|---|---|---|
| Launch Stage 2 | Game opens successfully | Pass |
| Press SPACE during flight | Bird speed increases | Pass |
| Press SPACE twice | Boost activates only once | Pass |
| Pause during flight | Bird stops moving | Pass |
| Resume game | Game continues | Pass |
| Destroy all targets | YOU WIN | Pass |
| Restart game | Score 0, attempts 3, targets 3 | Pass |
| Press SPACE while paused | No boost | Pass |
| Boost on next launch | Boost available again | Pass |

## Observed Results

Both stages compiled and ran successfully.

Stage 1 and Stage 2 were completed with a winning
score of 300.

The speed boost increased bird speed during flight.
Pause, resume and restart were tested in Stage 2.

## Debugging and Retesting

Bug: Incorrect Stage2 filename in Makefile clean command.

Fix: Changed Stage2f to Stage2.

Final manual retests passed: Stage 1 pause/resume, SPACE during pause, and boost on the next launch.