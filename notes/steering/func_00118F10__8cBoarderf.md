# cBoarder::func_00118F10 (ai/boarder), 99.28% without this form

Matches (w01, round 3, 991111b) with a plain loop (bulletin 121) when every read goes through a getter:

    for (int i = 0; i < roster->getCount(); i++) {
        cBoarder* other = D_00337C58->getGame()->func_001814A8(i);
        if (D_00337C58->getGame()->func_001814A8(i)->getPlace() == place) {
            speed = ~other->getVel();
            break;
        }
    }

All five are needed (each of the 31 smaller sets gives 46.9%). Sources: getGame is SSX 3's cSSXApp::getGame, and Tricky's
func_0017C348 looks like its copy (InGame and InFE are next to it, 0x17C318 and 0x17C308); getVel is SSX 3's
getVelocity. The count of the roster and the rider's place (0x110) have no getter with a source yet, so it isn't used.
The source still has the guarded do from before.

Settled: the coordinator accepted the two descriptive getters (item 57), and the form is in the source. Other forms of the
lookup, with all getters: `other` in the condition 45.6%, `other` declared inside the if 91.3%, no local 91.3%. Retail makes both
calls and keeps the first result in s1. For the user's list: the rider is looked up twice in the source.
