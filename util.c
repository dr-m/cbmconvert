/**
 * @file util.c
 * Utility functions
 * @author Marko Mäkelä (marko.makela at iki.fi)
 */

/*
** Copyright © 1993-1997,2001,2021 Marko Mäkelä
**
**     This program is free software; you can redistribute it and/or modify
**     it under the terms of the GNU General Public License as published by
**     the Free Software Foundation; either version 2 of the License, or
**     (at your option) any later version.
**
**     This program is distributed in the hope that it will be useful,
**     but WITHOUT ANY WARRANTY; without even the implied warranty of
**     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**     GNU General Public License for more details.
**
**     You should have received a copy of the GNU General Public License
**     along with this program; if not, write to the Free Software
**     Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

#include <stdio.h>
#include <string.h>
#include "util.h"

/** Convert a file name to a printable null-terminated string.
 * @param name  the PETSCII file name to be converted
 * @return      the corresponding ASCII file name
 */
const char*
getFilename (const struct Filename* name)
{
  static char buf[sizeof name->name + 5];
  char *b;

  if (!name)
    return 0;

  /* remove trailing shifted spaces */
  memcpy(buf, name->name, sizeof name->name);
  b = &buf[sizeof name->name];
  *b = '\0';
  while (b > buf && *b == '\xA0')
    b--;
  *b = '\0';

  for (b = buf; *b; b++)
    if (*b >= '\x41' && *b <= '\x5A')
      *b -= '\x41' - 'a';
    else if (*b >= '\xC1' && *b <= '\xDA')
      *b -= '\xC1' - 'A';
    else if (*b >= '\x61' && *b <= '\x7A')
      *b -= '\x61' - 'A';
    else if (*b < '\x20' || *b > '\x5F')
      *b = '_'; /* non-ASCII character */

  switch (name->type) {
  case NUL:
    break;
  case DEL:
    strcat (buf, ",del");
    break;
  case SEQ:
    strcat (buf, ",seq");
    break;
  case PRG:
    strcat (buf, ",prg");
    break;
  case USR:
    strcat (buf, ",usr");
    break;
  case REL:
    sprintf (buf + strlen(buf), ",l%02X", name->recordLength);
    break;
  case CBM:
    strcat (buf, ",cbm");
    break;
  }

  return buf;
}
