// sub_35503 @ 0x35503 size 0xac
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_35503@<eax>(int a1@<esi>, int a2, int a3)
{
  __int16 v3; // cx
  int v4; // eax
  __int16 v5; // ax
  int v6; // ecx
  int v7; // eax
  int result; // eax
  __int16 v9; // ax
  __int16 v10; // ax

  v3 = 64;
  if ( *(_BYTE *)(a1 + 3) != 0 )
  {
    v3 = *(unsigned __int8 *)(*(_DWORD *)(a1 + 48) + 4);
    if ( *(_BYTE *)(*(_DWORD *)(a1 + 48) + 4) == 0 )
    {
      *(_BYTE *)(a1 + 121) = 1;
LABEL_5:
      v5 = (unsigned __int8)sub_352DD() >> 1;
      v6 = v5;
      *(_BYTE *)(a1 + 123) = v5;
      LOWORD(v7) = (unsigned __int8)byte_50C98[v5];
      LOWORD(v6) = *((unsigned __int8 *)&unk_50D17 - v6);
      result = v6 | (16 * v7);
      goto LABEL_14;
    }
  }
  v4 = *(_DWORD *)(a1 + 36);
  *(_BYTE *)(a1 + 121) = 0;
  if ( *(_BYTE *)(v4 + 14) == 0 )
    goto LABEL_5;
  if ( *(_BYTE *)(a2 + 65) == 15 )
    v9 = (unsigned __int8)byte_4EDE8[*(unsigned __int8 *)(a3 + 1)];
  else
    v9 = (unsigned __int8)byte_4EDD8[*(unsigned __int8 *)(a2 + 65)];
  *(_BYTE *)(a1 + 123) = v9;
  v10 = v3 + v9 - 64;
  if ( v10 <= 127 )
  {
    if ( v10 < 0 )
      LOBYTE(v10) = 0;
  }
  else
  {
    LOBYTE(v10) = 127;
  }
  *(_BYTE *)(a1 + 122) = v10;
  result = sub_35D37(a1);
LABEL_14:
  *(_BYTE *)(a1 + 80) = result;
  byte_F45DC = result;
  return result;
}

