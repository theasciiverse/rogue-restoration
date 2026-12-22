/* Asciiverse, Windows only: PDCurses has no terminfo. Rogue 5.2 asks it
   for standout codes to mark the player's line in the score list it
   prints after the game; on Windows that line is not marked. */
#ifndef AV_TERM_H
#define AV_TERM_H
#define tigetstr(cap) ((char *)0)
#define tputs(str, affcnt, putc) 0
#endif
