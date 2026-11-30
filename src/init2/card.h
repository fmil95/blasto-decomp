#ifndef CARD_H
#define CARD_H

/* Memory card status messages. A static table in a header, so every file
 * that includes it gets its own copy (as in the original build). */
static char *D_cardMessages[4] = {
    "CARD FORMATTED",
    "CARD UNFORMATTED",
    "BAD CARD",
    "NO CARD FOUND",
};

#endif /* CARD_H */
