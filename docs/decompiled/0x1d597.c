// sub_1D597 @ 0x1d597 size 0xf2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_1D597()
{
  double v0; // st7
  float v2; // [esp+0h] [ebp-Ch]
  float v3; // [esp+0h] [ebp-Ch]
  float v4; // [esp+4h] [ebp-8h]

  word_CBA32 = 0;
  word_CBA16 = 512;
  word_CBA1E = 255 - BYTE2(dword_CBB62);
  word_CBA24 = 255 - BYTE2(dword_CBB62);
  word_CBA2A = 255 - BYTE2(dword_CBB62);
  word_CBA30 = 255 - BYTE2(dword_CBB62);
  word_CBA34 = 102;
  word_CBA36 = 102;
  word_CBA38 = 102;
  word_CBA3A = 102;
  word_CBA3C = 102;
  sub_1F243(5, &unk_482D8);
  v0 = (double)word_CBA1E;
  v2 = v0;
  sub_27FDC(v2, 128.0);
  v3 = (((v0 + 1.0) * v0 + 1.0) * v0 + 1.0) * v0 + 1.0;
  sub_27FDC(v3, 5.0);
  v4 = v0;
  sub_27FDC(512.0, v4);
  word_CBA0A = sub_27FAD(512.0);
  word_CBA10 = 512;
  return sub_1F243(2, &unk_482D2);
}

