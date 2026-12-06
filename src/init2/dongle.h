#ifndef DONGLE_H
#define DONGLE_H

#include "common.h"

/* The original calls the PC file server without libsn.h's prototypes in
 * scope (PCopen gets only two arguments), so they are declared without. */
extern int PCinit();
extern int PCopen();
extern int PCread();
extern int PCclose();

#endif /* DONGLE_H */
