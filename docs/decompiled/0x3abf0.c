// sub_3ABF0 @ 0x3abf0 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3ABF0(unsigned __int8 a1, int a2)
{
  if ( a1 <= 0x3Fu )
    return sub_3AB5F(a2);
  else
    return sub_3AB18(a2);
}

