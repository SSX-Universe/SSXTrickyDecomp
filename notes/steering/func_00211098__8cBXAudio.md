# func_00211098__8cBXAudio (sound/bxaudio), from w13

Main: 98.7%. It MATCHES with a local pointer to the array the loop clears:

    ClearBankUse();
    int* handles = Unknown6E0C;
    while (i >= 0) {
        handles[i] = -1;
        i--;
    }

`int none = -1;` before the loop, with `Unknown6E0C[i] = none;` in it, matches as well.

What it changes: GCC puts a `(use 0)` between a call and a loop that follows it directly, and that takes an issue slot from the
loop count. Any statement between ClearBankUse and the loop stops it, so retail had one there, but not which.
Against: the pointer (or the -1) is there only for the match. Without a local: the loop through an inline that takes the array
(96.7%), an inline getter or setter for the element (98.7%), the store and the call in an inline (96.7%), the store after the
call (96.7%), 60 combinations of the count's place and the loop's form (at best 98.7%).
