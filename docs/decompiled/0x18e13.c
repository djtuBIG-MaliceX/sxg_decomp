// sub_18E13 @ 0x18e13 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __stdcall sub_18E13(unsigned int a1, int a2)
{
  __int64 result; // rax

  result = a1;
  do
  {
    *(_DWORD *)(a1 + 8 * a2 - 8) = 0;
    *(_DWORD *)(a1 + 8 * a2-- - 4) = 0;
  }
  while ( a2 != 0 );
  return result;
}

