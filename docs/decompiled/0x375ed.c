// sub_375ED @ 0x375ed size 0xd9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_375ED(int a1, _BYTE *a2)
{
  int v2; // ebx
  unsigned __int8 v3; // al
  __int16 v4; // dx
  unsigned __int8 v5; // cl
  unsigned __int8 v6; // al
  unsigned __int8 result; // al

  v2 = *(_DWORD *)(a1 + 36);
  if ( *(_BYTE *)(a1 + 3) == 1 )
  {
    byte_F45B9 = 0;
    byte_F45BA = 0;
    *(_BYTE *)(a1 + 103) = 0;
    v3 = 48;
  }
  else
  {
    byte_F45B9 = sub_371C8(a1, (int)a2);
    sub_37237(a1, (int)a2);
    v3 = a2[7];
  }
  if ( a2 != nullptr && *a2 == 0xFF )
    v3 = 0;
  v4 = *(unsigned __int8 *)(v2 + 21);
  if ( v4 != 64 )
  {
    v5 = byte_4F828[(__int16)(v4 + *(unsigned __int8 *)(a1 + 101))];
    if ( *(unsigned __int8 *)(v2 + 21) <= 0x40u )
    {
      if ( v3 > v5 )
LABEL_12:
        v3 = byte_4F828[(__int16)(v4 + *(unsigned __int8 *)(a1 + 101))];
    }
    else if ( v3 < v5 )
    {
      goto LABEL_12;
    }
  }
  v6 = byte_4F8D0[v3 & 0x3F];
  HIBYTE(word_F45B7) = v6;
  if ( a2 != nullptr && *a2 == 0xFF && v6 < a2[7] )
    HIBYTE(word_F45B7) = a2[7];
  result = sub_372E8(a1);
  byte_F45BB = result;
  if ( a2 != nullptr && *a2 == 0xFF && result != 0 && result < 17 * (unsigned int)(unsigned __int8)a2[10] )
  {
    result = 17 * a2[10];
    byte_F45BB = result;
  }
  return result;
}

