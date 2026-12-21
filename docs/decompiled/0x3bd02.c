// sub_3BD02 @ 0x3bd02 size 0x6e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_3BD02@<ax>(int a1@<esi>)
{
  int v1; // ecx
  int v2; // eax
  unsigned __int8 v3; // al
  __int16 result; // ax
  char v5; // al

  v1 = *(_DWORD *)(a1 + 36);
  if ( byte_CF1E0 == 1 && *(_BYTE *)(v1 + 7) == 1 )
    v2 = *(_DWORD *)(a1 + 52);
  else
    v2 = *(_DWORD *)(a1 + 48);
  if ( *(_BYTE *)(v2 + 4) != 0 )
  {
    *(_BYTE *)(a1 + 121) = 0;
    if ( *(_BYTE *)(v1 + 14) != 0 )
    {
      v5 = *(_BYTE *)(v2 + 4);
      *(_BYTE *)(a1 + 122) = v5;
      *(_BYTE *)(a1 + 123) = v5;
      result = sub_35D37(a1);
      goto LABEL_10;
    }
  }
  else
  {
    *(_BYTE *)(a1 + 121) = 1;
  }
  v3 = (unsigned __int8)sub_352DD() >> 1;
  *(_BYTE *)(a1 + 123) = v3;
  result = *((unsigned __int8 *)&unk_50D17 - v3) | (unsigned __int16)(16 * (unsigned __int8)byte_50C98[v3]);
LABEL_10:
  *(_BYTE *)(a1 + 80) = result;
  byte_F45DC = result;
  return result;
}

