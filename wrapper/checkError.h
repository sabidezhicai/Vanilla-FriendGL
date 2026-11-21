#pragma once

#ifdef DEBUG
#define GL_CALL(_CALL) do{ _CALL; checkError(#_CALL); }while(0);
#else
#define GL_CALL(_CALL) _CALL;
#endif

void checkError(const char* stmt);