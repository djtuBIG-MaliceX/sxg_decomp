// sub_35D37 @ 0x35d37 size 0x66
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_35D37(int a1)
{
  int v1; // eax
  char v2; // cl
  char v3; // al
  int v4; // ecx
  int v5; // edx
  char v6; // al
  char v7; // cl
  unsigned __int8 v8; // al

  v1 = *(_DWORD *)(a1 + 36);
  v2 = 0;
  if ( byte_CF1C3 != 0 || *(_BYTE *)(v1 + 220) != byte_CF1C4 )
  {
    v4 = *(unsigned __int8 *)(v1 + 14);
    v3 = byte_50C98[v4];
    v2 = *((_BYTE *)&unk_50D17 - v4);
  }
  else
  {
    v3 = 0;
  }
  v5 = *(unsigned __int8 *)(a1 + 122);
  v6 = byte_4EF10[v5] + v3;
  if ( (unsigned __int8)v6 > 0xFu )
    v6 = 15;
  v7 = *((_BYTE *)&unk_4EF8F - v5) + v2;
  v8 = 16 * v6;
  if ( (unsigned __int8)v7 > 0xFu )
    v7 = 15;
  return (unsigned __int8)v7 | v8;
}

