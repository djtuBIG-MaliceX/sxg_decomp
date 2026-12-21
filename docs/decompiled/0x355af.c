// sub_355AF @ 0x355af size 0xd8
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __fastcall sub_355AF(int a1, int a2, int a3, unsigned __int8 *a4, int a5)
{
  unsigned __int8 v5; // al
  unsigned __int8 v6; // al
  char result; // al

  sub_351E4(a2, a1, a3, a5, (int)a4);
  sub_37170(a3);
  byte_F45C6 = a4[6] == 0 ? 0 : 0x80;
  *(_BYTE *)(a3 + 11) = 0;
  v5 = a4[5] & 7;
  if ( v5 >= 2u )
    *(_BYTE *)(a3 + 11) = 8;
  LOBYTE(word_F45B7) = byte_4EE68[v5];
  sub_32A77(a3, a4);
  sub_375ED(a3, a4);
  sub_352F6(a5, a4);
  sub_3537A(a5, a3, (int)a4);
  sub_353F7(a5, a4, (_BYTE *)a3);
  v6 = a4[68];
  if ( v6 != 0 )
  {
    *(_WORD *)(a3 + 16) = word_4EE6C[v6];
    *(_BYTE *)(a3 + 113) = 1;
    sub_32CEE(*(_WORD *)a3);
  }
  else
  {
    *(_WORD *)(a3 + 16) = 0;
  }
  sub_35474((int)a4, a3, a5);
  sub_35503(a3, (int)a4, a5);
  sub_36F41(a3);
  result = 2 * *(_BYTE *)(a3 + 118);
  *(_BYTE *)(a3 + 114) = -1 - result;
  return result;
}

