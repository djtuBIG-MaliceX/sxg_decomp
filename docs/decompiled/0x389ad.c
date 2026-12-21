// sub_389AD @ 0x389ad size 0xb4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_389AD()
{
  __int16 v0; // si
  __int16 v1; // di
  __int16 v2; // ax
  unsigned __int8 v3; // ch
  __int16 v4; // dx
  __int16 v5; // cx
  __int16 result; // ax

  v0 = (unsigned __int8)byte_50108[(unsigned __int16)word_F48E4];
  v1 = (unsigned __int8)byte_4FA60[(unsigned __int16)word_F48E6];
  unk_F46AE = sub_3877A(v1 + (unsigned __int8)byte_50188[-(unsigned __int16)word_F48E4]);
  v2 = sub_3877A(v1 + v0);
  word_F4680[v3] = v2;
  LOWORD(dword_F4638) = sub_3877A((unsigned __int8)byte_4FA60[(unsigned __int16)word_F48E8] + 24 + v4);
  word_F4670 = dword_F4638;
  unk_F46A4 = dword_F4638;
  result = sub_3877A(v5 + v0);
  LOWORD(dword_F463C) = result;
  word_F4674 = result;
  unk_F46A6 = result;
  return result;
}

