#ifndef __MGS_TAKABE_TELOP_H__
#define __MGS_TAKABE_TELOP_H__

void *NewTelopSet( int name, int where );
void *NewTelop2( int x, int y, int timer, int reload, int tex1, int tex2 );
void *NewTelop( int x, int y, int timer, int reload, int tex );

#endif // __MGS_TAKABE_TELOP_H__
