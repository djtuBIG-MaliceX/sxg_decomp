// sub_39138 @ 0x39138 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_39138()
{
  int v0; // ecx
  bool v1; // cc
  __int16 *v2; // ecx
  __int16 result; // ax

  v0 = (unsigned __int16)dword_F4D0C;
  LOWORD(dword_F4D0C) = dword_F4D0C + 1;
  v1 = (unsigned __int16)dword_F4D0C <= 0x200u;
  v2 = &word_F4908[v0];
  result = *v2;
  *v2 = -2;
  if ( !v1 )
    LOWORD(dword_F4D0C) = 0;
  return result;
}

