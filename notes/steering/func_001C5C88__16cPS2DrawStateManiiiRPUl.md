# func_001C5C88__16cPS2DrawStateManiiiRPUl (render/bxps2tex), 96.1%, w15

The repo has 91.2%. An empty `do {} while (0);` behind `packet = p + 27;` in stage 0 of shaders 1 to 4 gives 96.1%; with the assignment inside it, 94.6%.
It keeps the load of D_00337C58 behind the packet's stores, as in retail. So the original may have had a macro of that kind there (a guess).

w07, 2026-12-24: the repo has 93.1% now (x()/y()/z() accessors). Reading D_00337C58 through a union in shaders 1 to 4 gives 99.65%:
`reinterpret_cast<uApp*>(&D_00337C58)->app->...` with `union uApp { cApplication* app; int i; };`. Not committed.
This rules the macro guess above out: retail's `lui %hi(D_00337C58)` is among the stores, only the `lw` waits.
