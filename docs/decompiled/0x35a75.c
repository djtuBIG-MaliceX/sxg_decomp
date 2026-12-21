// sub_35A75 @ 0x35a75 size 0x42
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_35A75(unsigned __int16 a1)
{
  int v1; // eax
  unsigned __int16 v2; // ax

  sub_31902(1088, a1, byte_F45B6);
  LOWORD(v1) = (unsigned __int8)byte_F45B0;
  v2 = sub_357A0((unsigned __int16)word_F45B4, v1);
  return sub_31991(1024, a1, v2);
}

