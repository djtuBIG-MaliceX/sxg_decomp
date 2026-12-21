// sub_3FBEC @ 0x3fbec size 0x62
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FBEC(int a1)
{
  unsigned __int8 v1; // al
  int v3; // eax

  v1 = byte_502C8[*(unsigned __int8 *)(a1 + 307)];
  if ( v1 >= 0x40u )
    return 0;
  *(_BYTE *)(a1 + 307) = v1;
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  *(_BYTE *)(a1 + 320) = v1;
  v3 = 288 * v1;
  *(_DWORD *)(a1 + 280) = &byte_CF289[v3];
  sub_3431F((int)&byte_CF260[v3]);
  *(_BYTE *)(a1 + 326) |= 1u;
  return 1;
}

