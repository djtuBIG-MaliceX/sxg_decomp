// sub_105E4 @ 0x105e4 size 0xc7
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_105E4(int this)
{
  _BYTE *v1; // edx
  _DWORD *v2; // esi
  void *v3; // edi
  _WORD *v4; // eax
  _BYTE *v6; // [esp+Ch] [ebp-10h]
  char *v7; // [esp+10h] [ebp-Ch]
  int v8; // [esp+14h] [ebp-8h]
  _WORD *v9; // [esp+18h] [ebp-4h]

  v9 = (_WORD *)(this + 2792);
  v8 = -3932 - this;
  v1 = (_BYTE *)(this + 3932);
  v6 = &unk_402A0;
  v2 = (_DWORD *)(this + 3868);
  v7 = (char *)(this + 3100);
  do
  {
    *(v2 - 208) = 0;
    v9[104] = 0;
    v1[16] = 0;
    v3 = v7;
    v7 += 48;
    memset(v3, 0, 0x30u);
    v4 = v9;
    *v2 = 0;
    ++v9;
    *v4 = 0x3FFF;
    LOBYTE(v4) = *v6;
    v6 += 4;
    *v1 = (_BYTE)v4;
    v2[24] = 0;
    *(v2 - 235) = -2147483632 - v8 - (_DWORD)v1;
    *(v1 - 1108) = 0;
    *(v1 - 1092) = 0;
    ++v2;
    ++v1;
  }
  while ( (int)&v1[v8] < 16 );
  *(_BYTE *)(this + 3948) = 1;
  *(_DWORD *)(this + 3032) = 0;
  *(_DWORD *)(this + 2996) = 0;
  *(_DWORD *)(this + 2992) = 0;
  return 0;
}

