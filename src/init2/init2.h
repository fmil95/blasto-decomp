#ifndef INIT2_H
#define INIT2_H

#include "common.h"
#include "psyq.h"

/* Memory card status messages. A static table in a header, so every file
 * that includes it gets its own copy (as in the original build). */
static char *D_cardMessages[4] = {
    "CARD FORMATTED",
    "CARD UNFORMATTED",
    "BAD CARD",
    "NO CARD FOUND",
};

#endif /* INIT2_H */
