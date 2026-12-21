// sub_372E8 @ 0x372e8 size 0x82
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_372E8(int a1)
{
  int v1; // esi
  unsigned __int8 v2; // cl
  unsigned __int8 v3; // al
  unsigned __int8 v4; // al
  unsigned __int8 result; // al

  v1 = *(_DWORD *)(a1 + 36);
  v2 = sub_34421(v1);
  if ( *(_BYTE *)(a1 + 3) == 0 && *(_BYTE *)(v1 + 79) != 0 )
  {
    v3 = *(_BYTE *)(a1 + 4) - 36;
    if ( v3 <= 0x3Du )
    {
      v4 = *(_BYTE *)((char)v3 + v1 + 112);
      if ( v4 != 0 )
      {
        v2 += (__int16)(*(char *)(v1 + 79) * v4) / 128;
        if ( v2 > 0x7Fu )
          v2 = 127;
      }
    }
  }
  if ( byte_CF1E0 == 1 )
    result = byte_4F6A8[v2];
  else
    result = byte_4F728[v2];
  if ( result < (unsigned __int8)byte_4F7A8[*(unsigned __int8 *)(a1 + 100)] )
    return byte_4F7A8[*(unsigned __int8 *)(a1 + 100)];
  return result;
}

