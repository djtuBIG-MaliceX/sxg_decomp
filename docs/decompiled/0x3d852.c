// sub_3D852 @ 0x3d852 size 0x7a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3D852(int a1)
{
  unsigned __int8 v1; // dl
  unsigned __int8 v2; // cl
  unsigned __int8 v4; // bl
  char v5; // cl

  if ( byte_CF1E0 != 0 )
    return 0;
  v1 = *(_BYTE *)(a1 + 307) >> 4;
  if ( v1 > 1u )
    return 0;
  v2 = *(_BYTE *)(a1 + 307) & 0xF;
  if ( v2 == 0 || v2 > 8u )
    return 0;
  v4 = *(_BYTE *)(a1 + 309);
  if ( v4 < 0x19u || v4 > 0x58u )
    return 0;
  v5 = v2 - 1;
  *(_BYTE *)(a1 + 326) |= 0x20u;
  *(_BYTE *)(a1 + 310) = v5;
  *(_BYTE *)(a1 + 309) = v5;
  *(_BYTE *)(a1 + 322) = v4;
  *(_BYTE *)(a1 + 321) = v1;
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

