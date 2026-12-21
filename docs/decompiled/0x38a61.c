// sub_38A61 @ 0x38a61 size 0x182
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_38A61(unsigned __int8 a1, unsigned __int8 a2)
{
  __int16 v2; // ax
  unsigned __int16 v3; // di
  unsigned __int16 v4; // si
  __int16 v5; // cx
  __int16 v6; // dx
  __int16 v7; // cx
  __int16 v8; // dx
  __int16 v9; // dx
  __int16 v10; // dx
  __int16 v11; // cx

  v2 = (unsigned __int8)byte_50188[a2]
     + (unsigned __int8)byte_50188[a1]
     + (unsigned __int8)byte_50188[(unsigned __int8)byte_CF1DC];
  v3 = v2 + (unsigned __int8)byte_50108[(unsigned __int8)byte_F4903];
  v4 = v2 + (unsigned __int8)byte_50188[-(unsigned __int8)byte_F4903];
  LOWORD(dword_F4620) = sub_3877A(v4);
  word_F4640 = dword_F4620;
  LOWORD(dword_F4624) = sub_3877A(v3);
  word_F4644 = dword_F4624;
  sub_3F333(560, v5);
  sub_3F333(542, dword_F4624);
  LOWORD(dword_F4628) = sub_3877A(v4 + (unsigned __int8)byte_4FA60[(unsigned __int8)byte_F4901] + 24);
  word_F4660 = dword_F4628;
  word_F4648 = dword_F4628;
  LOWORD(dword_F462C) = sub_3877A(v3 + v6);
  word_F4664 = dword_F462C;
  word_F464C = dword_F462C;
  sub_3F333(552, v7);
  sub_3F333(554, dword_F462C);
  sub_33224();
  v8 = (unsigned __int8)byte_4FA60[(unsigned __int8)byte_F4902];
  if ( byte_F4543 != 0 )
    v9 = v8 + 8;
  else
    v9 = v8 + 24;
  LOWORD(dword_F4630) = sub_3877A(v4 + v9);
  word_F4668 = dword_F4630;
  word_F4650 = dword_F4630;
  LOWORD(dword_F4634) = sub_3877A(v3 + v10);
  word_F466C = dword_F4634;
  word_F4654 = dword_F4634;
  sub_3F333(518, v11);
  return sub_3F333(524, dword_F4634);
}

