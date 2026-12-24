# cAIUnknown3211A8::loadBank (_Unknown/tu_00157DA0), 88.8% without this form (w10, round 4, commit b786a564, reverted)

Matches with the test for the entry's data as a member of tAnimBankEntry that returns from two places:

    // Descriptive name: whether the bank's data is there.
    bool isLoaded()
    {
        if (!Header) {
            return false;
        }
        return true;
    }
    ...
    } else if (!Pending[index] && !Entries[index].isLoaded()) {

The two returns keep GCC from joining the entry's offset with that of the startLoad call, as in retail. `return Header != 0`
and `if (Header) return true; return false;` don't match.
Why it isn't used (bulletin 143): loadBank is the only place that tests Header from outside the class, and SSX 3 and the
PSP build have no such class, so nothing beside the match speaks for the member. The two tests inside the class
(load and updateLoad) match with isLoaded() as well as with Header itself, so they prove nothing either way.
For it: classes of SSX 3 have such a member (cRider::isLoaded, cWScriptCacheEntry::isLoaded).
