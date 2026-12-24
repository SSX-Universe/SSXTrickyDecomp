#ifdef SKIP_ASM
// 89.2%, see doc/problematic_functions.md
// Moves the first line into line; with skipBlank it trims lines and passes over empty ones.
bool CString::func_002B99F8(CString& line, bool skipBlank)
{
retry:
    if (!Length()) {
        return false;
    }
    if (!func_002B8C00(CString('\n'))) {
        line = *this;
        func_002B8950(0);
    } else {
        line = func_002B8C48();
        *this = func_002B8C78();
    }
    if (skipBlank) {
        line.func_002B9000();
        if (!line.Length()) {
            goto retry;
        }
    }
    return true;
}
