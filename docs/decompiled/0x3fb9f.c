// sub_3FB9F @ 0x3fb9f size 0x4d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FB9F(int a1)
{
  unsigned __int8 v1; // al
  char *v3; // [esp-4h] [ebp-8h]

  v1 = byte_502C8[*(unsigned __int8 *)(a1 + 307)];
  if ( v1 >= 0x40u )
    return 0;
  *(_BYTE *)(a1 + 307) = v1;
  *(_BYTE *)(a1 + 320) = v1;
  v3 = &byte_CF260[288 * v1];
  *(_DWORD *)(a1 + 280) = v3;
  sub_3431F((int)v3);
  *(_BYTE *)(a1 + 326) |= 1u;
  return 1;
}

