// sub_3244E @ 0x3244e size 0x10
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3244E(int a1)
{
  int result; // eax

  result = a1 + 1;
  if ( (__int16)(a1 + 1) >= 32 )
    return 0;
  return result;
}

