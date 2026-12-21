// sub_31B3C @ 0x31b3c size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31B3C(__int16 a1)
{
  int result; // eax

  for ( result = dword_E8A10; result != 0 && *(_WORD *)(result + 776) != a1; result = *(_DWORD *)(result + 784) )
    ;
  return result;
}

