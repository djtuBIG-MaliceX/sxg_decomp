// sub_31B5E @ 0x31b5e size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31B5E(int a1)
{
  int result; // eax

  for ( result = dword_E8A10; result != 0 && result != a1; result = *(_DWORD *)(result + 784) )
    ;
  return result;
}

