# Crazy Bird Challenge – Testing Report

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
| F5 | Destroy all targets | YOU WIN, score 300 | Pass |
| F5 | No attempts remaining | GAME OVER | Pass |
| F6 | Enter and restart | Start and reset game | Pass |
| F6 | Pause and resume | Freeze and resume game | Pending |
| F6 | Escape | Close game | Pass |

## Stage 2 Testing

| Test | Expected Result | Status |
|---|---|---|
| Launch Stage 2 | Game opens successfully | Pass |
| Press SPACE during flight | Bird velocity increases | Pass |
| Press SPACE twice | Boost activates only once | Pending |
| Press SPACE while paused | No boost | Pending |
| Restart game | Boost becomes available for next launch | Pending |

## Observed Results

Stage 1 was successfully completed with a score of 300. Block destruction was also tested separately, producing a score of 20.

Stage 2 was successfully launched, and the speed boost was observed during flight.

Remaining edge-case tests must be completed before final submission.