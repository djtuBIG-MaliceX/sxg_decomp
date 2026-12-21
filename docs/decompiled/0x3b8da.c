// sub_3B8DA @ 0x3b8da size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3B8DA(int a1)
{
  _BYTE v1[5]; // [esp+0h] [ebp-10h] BYREF
  _BYTE v2[11]; // [esp+5h] [ebp-Bh] BYREF

  v1[0] = -16;
  v1[1] = 126;
  v1[2] = (unsigned __int16)word_D3A60 < 0x10u ? word_D3A60 : 0;
  v1[3] = 6;
  v1[4] = 2;
  sub_30578(v2);
  v2[9] = -9;
  nullsub_7((int)v1, 15);
}

