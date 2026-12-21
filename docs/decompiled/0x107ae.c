// sub_107AE @ 0x107ae size 0xc7
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__thiscall sub_107AE(char *this)
{
  int v2; // ebx
  _DWORD *v3; // eax

  sub_12462(this + 8);
  v2 = 16;
  sub_1050A((int)(this + 40), 32, 16, (int (__thiscall *)(int))sub_104FE);
  sub_1050A((int)(this + 552), 40, 16, (int (__thiscall *)(int))sub_124D2);
  sub_1050A((int)(this + 1192), 32, 16, (int (__thiscall *)(int))sub_124EC);
  sub_1050A((int)(this + 1704), 32, 16, (int (__thiscall *)(int))sub_12500);
  sub_1050A((int)(this + 2216), 32, 16, (int (__thiscall *)(int))sub_12514);
  *((_DWORD *)this + 1015) = 0;
  sub_12264((PRKMUTEX)(this + 4028));
  *((_DWORD *)this + 1015) = 1;
  *(_DWORD *)this = 0;
  *((_DWORD *)this + 1) = 0;
  sub_105E4((int)this);
  *((_DWORD *)this + 749) = 0;
  *((_DWORD *)this + 748) = 0;
  v3 = this + 2856;
  do
  {
    *(v3 - 32) = 0;
    *v3++ = 0;
    --v2;
  }
  while ( v2 != 0 );
  *((_DWORD *)this + 730) = 1;
  return this;
}

