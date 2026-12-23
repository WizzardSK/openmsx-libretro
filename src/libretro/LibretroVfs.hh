// The frontend's VFS for the paths only it can open (LibretroVfs.cc).
#ifndef LIBRETRO_VFS_HH
#define LIBRETRO_VFS_HH

#include "FileOperations.hh"
#include "libretro.h"

// Asks the frontend for its VFS (version 3) and, where stdio can wrap it,
// routes "scheme://" paths through it (FileOperations::frontendFiles).
void openmsxVfsInit(retro_environment_t environ_cb);

#endif
