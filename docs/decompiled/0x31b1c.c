// sub_31B1C @ 0x31b1c size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31B1C(int a1)
{
  int result; // eax

  for ( result = dword_E8A10; result != 0 && *(_DWORD *)(result + 772) != a1; result = *(_DWORD *)(result + 784) )
    ;
  return result;
}

