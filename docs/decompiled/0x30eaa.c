// sub_30EAA @ 0x30eaa size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30EAA(int a1)
{
  int result; // eax

  for ( result = dword_E8A0C; result != 0 && *(_DWORD *)(result + 84) != a1; result = *(_DWORD *)(result + 100) )
    ;
  return result;
}

