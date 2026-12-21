// sub_20CF3 @ 0x20cf3 size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_20CF3(unsigned __int16 a1, unsigned __int16 a2)
{
  int result; // eax

  result = a1;
  if ( byte_4CEC0[64 * (unsigned __int8)byte_CB908 + a1] != -1 )
    dword_CBEB8[a1] = a2;
  return result;
}

