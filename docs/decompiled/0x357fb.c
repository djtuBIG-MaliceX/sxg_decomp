// sub_357FB @ 0x357fb size 0x1ec
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_357FB(unsigned __int16 a1)
{
  int v1; // eax
  unsigned __int16 v2; // ax

  sub_31832();
  sub_318BA(1152, a1, byte_F45C6);
  LOWORD(v1) = (unsigned __int8)byte_F45B0;
  v2 = sub_357A0((unsigned __int16)word_F45B4, v1);
  sub_31962(1024, a1, v2);
  sub_318BA(1088, a1, byte_F45B6);
  sub_318BA(1089, a1, byte_F45BA ^ (byte_F45B9 ^ byte_F45BA) & 0x1F);
  sub_318BA(1344, a1, byte_F45BC);
  sub_318BA(1345, a1, byte_F45BD);
  sub_318BA(1408, a1, byte_F45BE);
  sub_318BA(1409, a1, byte_F45BF);
  sub_318BA(1472, a1, byte_F45C0);
  sub_318BA(1473, a1, byte_F45DC);
  if ( byte_F45C7 >= 0 )
  {
    sub_318BA(1216, a1, byte_F45C7 | 0x80);
    sub_318BA(1217, a1, 0xFFu);
  }
  else
  {
    sub_318BA(1216, a1, byte_F45C7 & 0x7F);
    sub_318BA(1217, a1, 0);
  }
  sub_318BA(1280, a1, byte_F45CA);
  sub_318BA(1281, a1, byte_F45C9);
  sub_31962(1664, a1, (unsigned __int16)word_F45C4);
  sub_31962(256, a1, 0x8000);
  sub_31962(320, a1, dword_F45CC);
  sub_31962(1728, a1, dword_F45D4);
  sub_318BA(1536, a1, byte_F45CB);
  sub_31962(1600, a1, dword_F45D0);
  sub_318BA(1152, a1, word_F45B7 | HIBYTE(word_F45B7));
  sub_318BA(1153, a1, byte_F45BB);
  return sub_31844();
}

