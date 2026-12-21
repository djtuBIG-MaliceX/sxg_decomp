// sub_3BBE6 @ 0x3bbe6 size 0x11c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_3BBE6@<eax>(int a1@<esi>, int a2)
{
  _BYTE *v2; // ecx
  __int16 v3; // dx
  int v4; // edi
  __int16 v5; // dx
  __int16 v6; // ax
  __int16 v7; // ax
  __int16 v8; // ax
  __int16 v9; // ax
  int result; // eax
  __int16 v11; // [esp-Ch] [ebp-18h]
  unsigned __int8 *v12; // [esp+4h] [ebp-8h]
  __int16 v13; // [esp+8h] [ebp-4h]
  __int16 v14; // [esp+8h] [ebp-4h]

  v2 = *(_BYTE **)(a1 + 52);
  v12 = *(unsigned __int8 **)(a1 + 48);
  if ( byte_CF1E0 != 0 )
    v3 = (char)v2[29];
  else
    v3 = (char)v2[28];
  v4 = *(_DWORD *)(a1 + 36);
  v13 = v3 + *v12 - (unsigned __int8)v2[18];
  v5 = *(char *)(v4 + 183) + *(unsigned __int8 *)(v4 + 8) - 64;
  v6 = v5 + v13;
  if ( v5 < 0 )
  {
    if ( v13 < 0 && v6 >= 0 )
    {
      v11 = -128;
      goto LABEL_11;
    }
  }
  else if ( v13 >= 0 && v6 < 0 )
  {
    v11 = 127;
LABEL_11:
    v6 = v11;
  }
  v14 = 100 * v6 + (char)(v12[1] - 64);
  if ( byte_CF1E0 == 1 )
    v14 += (char)(v2[1] - 64);
  v7 = 16 * (*(char *)(v4 + 10) + 16 * (*(char *)(v4 + 9) - 8));
  if ( v7 != 0 )
  {
    if ( byte_CF1E0 != 0 )
      v8 = sub_3BB98(v7);
    else
      v8 = sub_3BBB9(v7, *v12);
    v14 += v8;
  }
  *(_WORD *)(a1 + 18) = v14;
  *(_WORD *)(a1 + 58) = 0;
  *(_WORD *)(a1 + 24) = 0;
  v9 = sub_34365(v4);
  result = sub_345DA(*(_WORD *)(v4 + 280) + v9 + v14, *(_BYTE *)(a1 + 143));
  word_F45C4 = result;
  return result;
}

