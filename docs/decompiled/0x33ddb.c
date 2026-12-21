// sub_33DDB @ 0x33ddb size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33DDB(int a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 53) != 0 )
    return sub_342BA(a2, 64, a1);
  return result;
}

