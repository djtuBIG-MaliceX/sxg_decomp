// sub_3BD70 @ 0x3bd70 size 0x121
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3BD70(int a1, int a2)
{
  unsigned __int8 *v2; // eax
  int v3; // eax
  char result; // al
  __int16 v5; // [esp-4h] [ebp-10h]

  sub_3BBE6(a1, a2);
  LOBYTE(word_F45B7) = 64;
  *(_BYTE *)(a1 + 12) = 2;
  *(_BYTE *)(a1 + 20) = 0;
  *(_BYTE *)(a1 + 98) = 0;
  *(_BYTE *)(a1 + 100) = 0;
  *(_BYTE *)(a1 + 101) = 14;
  sub_375ED(a1, nullptr);
  v2 = *(unsigned __int8 **)(a1 + 52);
  dword_F45CC = v2[20] + (v2[19] << 8);
  dword_F45D4 = v2[23] + (v2[22] << 8);
  dword_F45D0 = v2[26] + ((v2[25] + (v2[24] << 8)) << 8);
  byte_F45CB = v2[27];
  *(_BYTE *)(a1 + 119) = 0;
  *(_BYTE *)(a1 + 117) = 0x80;
  *(_BYTE *)(a1 + 118) = sub_3C041(a1, a2);
  *(_BYTE *)(a1 + 113) = 0;
  byte_F45C0 = sub_377B6(a1);
  *(_BYTE *)(a1 + 116) = (unsigned __int8)byte_F45C0 >> 1;
  *(_BYTE *)(a1 + 106) = 0;
  *(_BYTE *)(a1 + 113) = 0;
  byte_F45C9 = 4;
  *(_BYTE *)(a1 + 112) = -1;
  sub_3C52C(a1);
  if ( byte_CF1E0 != 0 )
    v3 = *(_DWORD *)(a1 + 52);
  else
    v3 = *(_DWORD *)(a1 + 48);
  LOWORD(v3) = *(unsigned __int8 *)(v3 + 11);
  v5 = word_50B98[(__int16)sub_35B96(a1, a2, v3)];
  *(_WORD *)(a1 + 26) = v5;
  *(_WORD *)(a1 + 28) = 0;
  *(_BYTE *)(a1 + 81) = -16;
  sub_35D9D(a1, v5);
  *(_BYTE *)(a1 + 81) = 0x80;
  sub_35EAB(a1);
  sub_3BD02(a1);
  sub_36F41(a1);
  result = 2 * *(_BYTE *)(a1 + 118);
  *(_WORD *)(a1 + 16) = 0;
  *(_BYTE *)(a1 + 114) = -1 - result;
  return result;
}

