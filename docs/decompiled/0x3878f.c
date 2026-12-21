// sub_3878F @ 0x3878f size 0xf3
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3878F(unsigned __int8 a1, unsigned __int8 a2)
{
  __int16 v2; // ax
  unsigned __int16 v3; // di
  unsigned __int16 v4; // si
  __int16 v5; // cx
  __int16 v6; // cx
  __int16 v7; // cx
  __int16 v8; // cx
  __int16 result; // ax

  v2 = (unsigned __int8)byte_50188[a2]
     + (unsigned __int8)byte_50188[a1]
     + (unsigned __int8)byte_50188[(unsigned __int8)byte_CF1DC];
  v3 = v2 + (unsigned __int8)byte_50108[(unsigned __int8)byte_F4903];
  v4 = v2 + (unsigned __int8)byte_50188[-(unsigned __int8)byte_F4903];
  LOWORD(dword_F4620) = sub_3877A(v4);
  LOWORD(dword_F4624) = sub_3877A(v3);
  LOWORD(dword_F4628) = sub_3877A(v4 + (unsigned __int8)byte_4FA60[(unsigned __int8)byte_F4901] + 24);
  word_F4660 = dword_F4628;
  LOWORD(dword_F462C) = sub_3877A(v3 + v5);
  word_F4664 = dword_F462C;
  sub_33224();
  v6 = (unsigned __int8)byte_4FA60[(unsigned __int8)byte_F4902];
  if ( byte_F4543 != 0 )
    v7 = v6 + 8;
  else
    v7 = v6 + 24;
  LOWORD(dword_F4630) = sub_3877A(v4 + v7);
  word_F4668 = dword_F4630;
  result = sub_3877A(v3 + v8);
  LOWORD(dword_F4634) = result;
  word_F466C = result;
  return result;
}

