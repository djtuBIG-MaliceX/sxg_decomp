// sub_30EC4 @ 0x30ec4 size 0x17
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30EC4(int a1)
{
  int result; // eax

  for ( result = dword_E8A0C; result != 0 && result != a1; result = *(_DWORD *)(result + 100) )
    ;
  return result;
}

