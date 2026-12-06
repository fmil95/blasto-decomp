#ifndef ASMPATH_H
#define ASMPATH_H

/* Where the asm of the sources shared by BLASTO.EXE and BABES.EXE lives. */
#ifdef VERSION_BABES
#define BLASTO_ASM "../asm/babes/nonmatchings/blasto"
#else
#define BLASTO_ASM "../asm/blasto/nonmatchings/blasto"
#endif

#endif /* ASMPATH_H */
