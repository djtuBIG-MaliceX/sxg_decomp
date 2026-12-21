// sub_39E97 @ 0x39e97 size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39E97(__int16 a1)
{
  if ( a1 < 51 )
    return dword_F349C + (a1 << 8);
  else
    return sub_31B3C(a1 - 51);
}

