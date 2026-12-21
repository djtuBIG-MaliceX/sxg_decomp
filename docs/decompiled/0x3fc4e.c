// sub_3FC4E @ 0x3fc4e size 0x5e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FC4E(int a1)
{
  unsigned __int8 v1; // cl
  unsigned __int8 v2; // dl
  unsigned __int8 v3; // dl

  v1 = *(_BYTE *)(a1 + 306) & 0xF;
  if ( v1 >= 8u )
    return 0;
  v2 = *(_BYTE *)(a1 + 307);
  if ( v2 < 0xDu || v2 > 0x5Bu )
    return 0;
  *(_BYTE *)(a1 + 321) = v1;
  v3 = v2 - 13;
  *(_BYTE *)(a1 + 320) = v3;
  *(_BYTE *)(a1 + 326) |= 0x20u;
  *(_DWORD *)(a1 + 280) = &byte_E6280[1264 * v1 + 16 * v3];
  return 1;
}

