// sub_328A7 @ 0x328a7 size 0x1d0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_328A7@<ax>(unsigned __int16 *a1@<esi>)
{
  int v1; // ebp
  int v2; // edi
  int v3; // edi
  unsigned __int8 v4; // al
  char v5; // al

  v1 = *((_DWORD *)a1 + 9);
  v2 = *((_DWORD *)a1 + 11);
  byte_F45C0 = sub_377B6(a1);
  if ( *((_BYTE *)a1 + 3) == 1 )
    LOBYTE(word_F45B7) = 64;
  else
    LOBYTE(word_F45B7) = byte_4EE68[*(_BYTE *)(v2 + 5) & 7];
  sub_375ED(a1, v2);
  if ( *((_BYTE *)a1 + 121) == 0 && *(_BYTE *)(v1 + 14) != 0 )
    *((_BYTE *)a1 + 80) = sub_35D37(a1);
  byte_F45DC = *((_BYTE *)a1 + 80);
  sub_36F41(a1);
  v3 = *a1;
  if ( *((_BYTE *)a1 + 2) == 1 )
  {
    v4 = *((_BYTE *)a1 + 107);
    *((_BYTE *)a1 + 110) = v4;
    sub_318BA(1280, v3, v4);
    sub_318BA(1281, v3, 0xFFu);
  }
  if ( *((_BYTE *)a1 + 3) == 1 )
  {
    word_F45C4 = sub_3470E(a1);
    sub_35789(v3, word_F45C4);
    sub_35EAB(a1);
    sub_35B55(a1);
    sub_35A75(v3);
    sub_31902(1089, v3, byte_F45BA ^ (byte_F45B9 ^ byte_F45BA) & 0x1F);
  }
  else
  {
    v5 = *((_BYTE *)a1 + 108);
    if ( v5 >= 0 )
    {
      sub_318BA(1216, v3, v5 | 0x80);
      sub_318BA(1217, v3, 0xFFu);
    }
    else
    {
      sub_318BA(1216, v3, v5 & 0x7F);
      sub_318BA(1217, v3, 0);
    }
  }
  sub_31902(1472, v3, byte_F45C0);
  sub_31902(1152, v3, word_F45B7 | HIBYTE(word_F45B7));
  sub_31902(1153, v3, byte_F45BB);
  sub_31902(1089, v3, byte_F45B9 + byte_F45BA);
  sub_31902(1344, v3, byte_F45BC);
  sub_31902(1345, v3, byte_F45BD);
  sub_31902(1408, v3, byte_F45BE);
  sub_31902(1409, v3, byte_F45BF);
  return sub_31902(1473, v3, byte_F45DC);
}

