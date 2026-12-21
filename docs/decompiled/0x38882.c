// sub_38882 @ 0x38882 size 0x12b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_38882()
{
  __int16 v0; // di
  __int16 v1; // si
  __int16 v2; // cx
  __int16 v3; // cx
  __int16 v4; // cx
  __int16 v5; // cx
  __int16 v6; // cx
  __int16 result; // ax

  v0 = (unsigned __int8)byte_50108[(unsigned __int16)word_F48EA];
  v1 = (unsigned __int8)byte_50188[-(unsigned __int16)word_F48EA];
  LOWORD(dword_F4620) = sub_3877A((unsigned __int8)byte_4FA60[(unsigned __int16)word_F48EC] + v1);
  unk_F46B0 = dword_F4620;
  unk_F469E = sub_3877A(v2 + v0);
  LOWORD(dword_F4624) = unk_F469E;
  LOWORD(dword_F4628) = sub_3877A((unsigned __int8)byte_4FA60[(unsigned __int16)word_F48EE] + 24 + v1);
  word_F4660 = dword_F4628;
  unk_F46A8 = dword_F4628;
  LOWORD(dword_F462C) = sub_3877A(v3 + v0);
  word_F4664 = dword_F462C;
  unk_F46AA = dword_F462C;
  sub_33224();
  v4 = (unsigned __int8)byte_4FA60[(unsigned __int16)word_F48F0];
  if ( byte_F4543 != 0 )
    v5 = v4 + 21;
  else
    v5 = v4 + 37;
  unk_F4686 = sub_3877A(v5 + v1);
  LOWORD(dword_F4630) = unk_F4686;
  word_F4668 = unk_F4686;
  result = sub_3877A(v6 + v0);
  unk_F468C = result;
  LOWORD(dword_F4634) = result;
  word_F466C = result;
  return result;
}

