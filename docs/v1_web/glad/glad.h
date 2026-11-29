#pragma once

#include <GLES3/gl3.h>

#ifndef GL_FRONT_AND_BACK
#define GL_FRONT_AND_BACK 0x0408
#endif
#ifndef GL_LINE
#define GL_LINE 0x1B01
#endif
#ifndef GL_FILL
#define GL_FILL 0x1B02
#endif

#ifndef glPolygonMode
#define glPolygonMode(face, mode) ((void)0)
#endif
