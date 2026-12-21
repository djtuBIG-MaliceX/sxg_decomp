// sub_1D1C3 @ 0x1d1c3 size 0xc5
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1D1C3(unsigned __int16 a1, unsigned __int16 a2)
{
  __int16 v2; // ax
  float v4; // [esp+0h] [ebp-Ch]
  float v5; // [esp+4h] [ebp-8h]
  float v6; // [esp+4h] [ebp-8h]

  word_CBA04 = 499 * a1 / 127 + 13;
  word_CB9FC = word_CBA04;
  if ( a1 > 0xAu )
    v5 = 52.0 * 52.0;
  else
    v5 = (double)word_CBA04 * (double)word_CBA04;
  v4 = 13.0 * 13.0;
  sub_27FDC(v4, v5);
  v6 = 13.0 * 13.0 * flt_4B710[a2] * 512.0;
  v2 = sub_27FAD(v6);
  if ( v2 == 0 )
    v2 = a2 != 0;
  word_CBA52 = v2;
  sub_1F243(2, &unk_482D0);
  return sub_1F243(1, &unk_482D4);
}

