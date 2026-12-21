// sub_211F9 @ 0x211f9 size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_211F9(unsigned __int16 a1, unsigned __int16 a2)
{
  int result; // eax

  result = a1;
  if ( byte_4CEC0[64 * (unsigned __int8)byte_CB908 + a1] != -1 )
    return sub_259AC(a1, a2);
  return result;
}

