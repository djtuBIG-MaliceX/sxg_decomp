// sub_3CEC5 @ 0x3cec5 size 0xda
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3CEC5(int a1)
{
  char result; // al
  unsigned __int16 v2; // cx
  unsigned __int16 v3; // dx
  unsigned __int16 v4; // dx
  int v5; // edx
  unsigned __int8 v6; // cl

  result = a1;
  *(_BYTE *)(*(unsigned __int16 *)(a1 + 292) + a1 + 330) = *(_BYTE *)(a1 + 313);
  v2 = *(_WORD *)(a1 + 292);
  if ( v2 >= 6u )
  {
    HIBYTE(v3) = *(_BYTE *)(a1 + 330);
    *(_WORD *)(a1 + 292) = v2 - 1;
    LOBYTE(v3) = *(_BYTE *)(a1 + 331);
    if ( (*(unsigned __int8 *)(a1 + 332) | (v3 << 8)) != 0x10101 )
      *(_DWORD *)(a1 + 284) = sub_34EBC;
    HIBYTE(v4) = *(_BYTE *)(a1 + 333);
    LOBYTE(v4) = *(_BYTE *)(a1 + 334);
    v5 = v4 - 257;
    if ( v5 != 0 )
    {
      if ( v5 == 1 )
        return sub_3CE44(*(_BYTE *)(a1 + 335), *(_BYTE *)(a1 + 336));
      else
        *(_DWORD *)(a1 + 284) = sub_34EBC;
    }
    else
    {
      v6 = *(_BYTE *)(a1 + 336);
      if ( *(_BYTE *)(a1 + 335) != 0 )
      {
        result = *(_BYTE *)(a1 + 335) - 1;
        if ( *(_BYTE *)(a1 + 335) == 1 )
        {
          byte_CF182[0] = byte_51778[v6];
          return sub_383FC(2);
        }
      }
      else
      {
        return sub_3CDCE(v6);
      }
    }
  }
  else
  {
    *(_WORD *)(a1 + 292) = v2 + 1;
  }
  return result;
}

