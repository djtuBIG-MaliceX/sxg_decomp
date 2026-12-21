// sub_37EC1 @ 0x37ec1 size 0x84
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37EC1()
{
  char *v0; // esi
  int v1; // eax

  byte_CF195 = 0;
  v0 = (char *)&unk_51400 + 7 * (unsigned __int8)byte_CF178;
  unk_CF179 = *(_DWORD *)v0;
  v0 += 4;
  *(_WORD *)&byte_CF17D = *(_WORD *)v0;
  byte_CF17F = v0[2];
  v1 = 16 * (unsigned __int8)byte_CF178;
  byte_CF194 = 65;
  *(_DWORD *)&byte_CF196 = *(_DWORD *)((char *)&unk_51380 + v1);
  *(_DWORD *)algn_CF19A = *(_DWORD *)((char *)&unk_51380 + v1 + 4);
  *(_WORD *)&algn_CF19A[4] = *(_WORD *)((char *)&unk_51380 + v1 + 8);
  unk_CF1A3 = *(_DWORD *)((char *)&unk_5138A + v1);
  *(_WORD *)&byte_CF1A7 = *(_WORD *)((char *)&unk_5138A + v1 + 4);
  byte_CF199 = byte_CF17C;
  sub_37CDC();
  sub_37CB2();
  byte_CF198 = ((unsigned __int8)byte_CF17B >> 1) + 64;
  byte_CF1A2 = byte_CF17F;
  byte_CF1A0 = byte_CF17A;
  return byte_CF17A;
}

