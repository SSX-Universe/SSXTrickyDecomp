Naming tools of n2. Run them from the root of your own tree with python3 -B.
apply_names.py <map.tsv> [--check]  renames in src, include, config and two docs, adds "descriptive" to the symbol row and
    puts the "// Descriptive name: ..." line at the header's declaration. Can be run again after a merge. It prints clashes
    ("exists already") and names it placed no line for. After a merge it can add symbol rows for names that only headers
    still used: look at the diff of config/us/symbol_addrs.txt.
unnamed_functions.py <files>        the func_ names of these files, with their body and every caller.
plain_accessors.py                  func_ getters and setters of members that already have a name.
names_n2_done.tsv                   what n2 has renamed (406d52bc, 083e2885).
names_n2_proposed.tsv               NOT applied: proposals from ai, bx, main, replay, object (p2, w08: take what you agree
    with) and fe, ui (n2 does those).
Before you take a name: git grep it. A member that a base class has as well sends the call to the wrong one (this happened
with isFinishWaitOver: cPlayer has it from cFinishLineControl too).
One name per address and per member: the folder that defines the class names it. Put your own maps here as names_<you>_*.tsv.

psp_files.py: EA's source file and line for each function of the SSX On Tour PSP debug build (from its line tables).
  python3 -B psp_files.py cPathEditNode         which file has the functions with this name
  python3 -B psp_files.py --file camera/        all functions of the files with this name
  From 2005: a hint for file names and for which file a function belongs to, not proof that Tricky had the same file.
