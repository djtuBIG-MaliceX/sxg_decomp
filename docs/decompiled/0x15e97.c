// sub_15E97 @ 0x15e97 size 0x29
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_15E97(int a1, int a2)
{
  int result; // eax
  int v3; // esi

  result = sub_27EF4(a2);
  v3 = result;
  if ( result != 0 )
  {
    sub_16733(a1, result, a2, 220);
    return v3;
  }
  return result;
}

