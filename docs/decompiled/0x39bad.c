// sub_39BAD @ 0x39bad size 0x79
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_39BAD(int a1, int a2)
{
  int v3; // eax
  _BYTE *v4; // eax
  char result; // al
  int v6; // [esp+Ch] [ebp-4h]

  v6 = 0;
  do
  {
    v3 = sub_39E97(a2);
    v4 = (_BYTE *)sub_39F81(v3, v6 + 13);
    *(_DWORD *)a1 = 16448;
    *(_DWORD *)(a1 + 4) = 64;
    *(_DWORD *)(a1 + 8) = 0x40000000;
    *(_DWORD *)(a1 + 12) = 1077952576;
    *(_BYTE *)(a1 + 2) = v4[2];
    *(_BYTE *)(a1 + 3) = v4[3];
    *(_BYTE *)(a1 + 4) = v4[4];
    *(_BYTE *)(a1 + 5) = v4[5];
    *(_BYTE *)(a1 + 6) = v4[6];
    *(_BYTE *)(a1 + 7) = v4[7];
    *(_BYTE *)(a1 + 8) = v4[8];
    *(_BYTE *)(a1 + 10) = v4[10];
    result = v4[9];
    *(_BYTE *)(a1 + 9) = result;
    a1 += 16;
    ++v6;
  }
  while ( (unsigned __int16)v6 < 0x4Fu );
  return result;
}

