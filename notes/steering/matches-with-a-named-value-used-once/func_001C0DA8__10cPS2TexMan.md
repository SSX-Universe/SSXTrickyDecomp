# cPS2TexMan::func_001C0DA8 (render/bxps2tex, 0x001C0DA8), w07

Matches with 991111b when the bias has one name, declared before the two branches and set in each. Without the name it's
99.8%: only the register of `x * 16.0f` differs. A local inside each branch gives 99.8% too. In the source since w07-parts:
the plain form.

```cpp
INCLUDE_ASM("render/bxps2tex", func_001C0DA8__10cPS2TexMan);
#ifdef SKIP_ASM
// The course has a pair of settings for one player and another for more; TEX1's K is -log2 of the first number, shifted
// by L (the second), with four fraction bits.
void cPS2TexMan::func_001C0DA8()
{
    cGame* game = D_00337C58->Unknown730;
    if (game && game->Unknown2C && game->Unknown2C->Unknown68) {
        float bias;
        if (game->Unknown298 == 1) {
            Unknown00 = 0;
            Unknown04 = game->Unknown2C->Unknown70;
            bias = -(logf(game->Unknown2C->Unknown6C) / 0.6931472f * (1 << Unknown04));
            Unknown08 = EA::Math::floatToInt(bias * 16.0f);
        } else {
            Unknown00 = 0;
            Unknown04 = game->Unknown2C->Unknown78;
            bias = -(logf(game->Unknown2C->Unknown74) / 0.6931472f * (1 << Unknown04));
            Unknown08 = EA::Math::floatToInt(bias * 16.0f);
        }
    } else {
        Unknown00 = 1;
        Unknown04 = 0;
        Unknown08 = 0;
    }
}
#endif
```
