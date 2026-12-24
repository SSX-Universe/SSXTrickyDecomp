# sp2: where the library folders stand (2026-12-24, before the limit)

Branch sp2-splits. Handed in: the names, numbers and folds in the EA libraries, and 105 library names from SSX 3 (0fa32a41 and later).

## Next step 1: the 203 library names without one in SSX 3 (func_left.tsv, class c)
Nothing is applied yet. I read the bodies and the vtables; mark them "recognised". Mangled names were checked with our compiler.
Change these against func_left.tsv:
- 0x2F44E0 is `__default_terminate` (it calls abort, and it is the first value of the pointer that __terminate calls), not __default_unexpected.
- 0x2F67B0 `terminate__Fv`, 0x2F67E8 `set_unexpected__FPFv_v`, 0x2F67F8 `unexpected__Fv`. Merged into other functions' asm: 0x2F67C8 __default_unexpected, set_terminate, __cp_exception_info, 0x2F4828 __sjpopnthrow, 0x2F4940 __eh_rtime_match.
- 0x2F43B8 `__do_global_dtors`, 0x2F4410 `__do_global_ctors` (__main calls it once).
- 0x2F4548 `__empty`, 0x2F46B0 `__sjthrow`, 0x2F4988 `__get_eh_table_version`, 0x2F4990 `__get_eh_table_language`, 0x2F4998 `old_find_exception_handler`, 0x2F4A70 `find_exception_handler`, 0x2F4BB8 `get_reg_addr`, 0x2F4D50 `__unwinding_cleanup`.
- 0x2F7B80 `fde_merge`, 0x2F7C80 `end_fde_sort`, 0x2F7EE8 `count_fdes`, 0x2F7F30 `add_fdes`.
- By the vtables: 0x2F6DC0 `what__C9exception`, 6DE8 `_$_13bad_exception`, 6E18 `__13bad_exception`, 6E80 `_$_9exception`, 6EB0 `__9exception`, 8B38 `what__C9bad_alloc`, 8B98 `_$_9bad_alloc`, 9288 `_$_10bad_typeid`, 92B8 `__10bad_typeid`, 9320 `_$_8bad_cast`, 9350 `__8bad_cast`.
- type info: 0x2F8D98 `__eq__C9type_infoRC9type_info`, 93B8 `__ne__...` the same, 93D8 `name__C9type_info`, 93E0 `__9type_infoPCc`, 9438 `before__C9type_infoRC9type_info`; 8E40, 8E70, 8F08 `dcast__C16__user_type_info` / `C14__si_type_info` / `C17__class_type_info` + `RC9type_infoiPvPC9type_infoT3`; 90E0 `__17__class_type_infoPCcPCQ217__class_type_info9base_infoUi`, 9170 `__14__si_type_infoPCcRC16__user_type_info`, 9200 `__16__user_type_infoPCc`; destructors `_$_`: 9150 class, 9268 user, 9EF8 array, 9F68 ptmd, 9FD8 ptmf, A048 func, A0B8 builtin, A128 attr, A198 pointer.
- 0x2F9928 `__is_pointer__FPv`, 9978 `__rtti_ptr`, 9998 `__rtti_attr`, 99C0 `__rtti_func`, 99E0 `__rtti_ptmf`, 9A00 `__rtti_ptmd`, 9A20 `__rtti_array`, 9A40 `__dynamic_cast`; from 0x2F9AF0 every 0x38: `__tf` + v x l i s b c w r d f Ui Ul Ux Us Uc Sc (their strings).
- 0x2F87A8 (now ctime) `__deregister_frame`. False names of the same kind: 0x2F8D68 `_$_9type_info`, 9100 `__tf17__class_type_info`, 9190 `__tf14__si_type_info`, 91E0 `_$_14__si_type_info`, 9218 `__tf16__user_type_info`, 93F8 `__tf9type_info`.
- The other proposals of func_left.tsv from 0x2F3108 to 0x2F8700 agree with the bodies I read; the code of 0x2F34E8 and 0x2F82E8 I didn't read.
- __empty, __unwinding_cleanup, __malloc_lock and __malloc_unlock are C++ in our source: they need C linkage from a header.
- Stay func_: 0x2E6290 (sceDmaRestart by its place, but it only stops the channel), 0x2F0B20 (second copy of setD4_CHCR), 0x2F70A8 (_fpadd_parts, the name is taken at 0x2F5C88), 0x2BAC00/40, and the ones in libpad, libmc, libcdvd, libdev and libmpeg without a proposal.

## Next step 2: measure the libraries again
Before: seed 20261224, 80 of 970 functions, 69 read naturally (86%), 1,057 of 1,258 lines (84%). The same 80 are to be read again.
Still long or plain: iSPCH_ChooseSentence, SNDDRV_initpacketbuffer, SNDI_patchtohdr, DTSENC_packscales40/51, HUFF_decompress, MEM_fill.
