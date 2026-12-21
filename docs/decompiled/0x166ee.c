// sub_166EE @ 0x166ee size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __stdcall sub_166EE(unsigned int a1)
{
  __int64 result; // rax
  int i; // ecx

  result = a1;
  for ( i = 364; i != 0; i -= 4 )
    *(_DWORD *)(a1 + i - 4) = 0;
  return result;
}

