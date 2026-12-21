// I think this object was originally implemented in assembly.
//
// mask.obj in 5thMix's MTS builds have no source filename (as GCC inserts
// a .file directive in the assembly output) and PSY-Q object parsers usually
// complain about an unknown record type or some other bullshit.

void SetExMask()
{
    // unknown psyq-specific debug function ?
    __asm__("break 1030");
}

#ifdef PAL
// The PAL object has an unfilled delay slot (lui/addiu/jr/nop = 16 bytes)
void *mts_get_bss_tail(void)
{
    // linker-defined symbol
    extern unsigned char _bss_orgend[];

    __asm__("lui $2, %%hi(_bss_orgend)\n\taddiu $2, $2, %%lo(_bss_orgend)" ::: "$2");
}
#else
void *mts_get_bss_tail(void)
{
    // linker-defined symbol
    extern unsigned char _bss_orgend[];

    return (void *)_bss_orgend;
}
#endif
