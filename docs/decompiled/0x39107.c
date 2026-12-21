// sub_39107 @ 0x39107 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39107(__int16 a1)
{
  int result; // eax
  bool v2; // cc

  result = (unsigned __int16)dword_F4D10;
  LOWORD(dword_F4D10) = dword_F4D10 + 1;
  v2 = (unsigned __int16)dword_F4D10 <= 0x200u;
  word_F4908[result] = a1;
  if ( !v2 )
    LOWORD(dword_F4D10) = 0;
  return result;
}

