// sub_162F9 @ 0x162f9 size 0x32
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_162F9(float *a1, int a2)
{
  int result; // eax

  if ( dword_57238 == 1 )
  {
    *a1 = flt_47BC0[a2];
    return (int)a1;
  }
  else
  {
    result = dword_57238 - 2;
    if ( dword_57238 == 2 )
    {
      result = dword_47C40[a2];
      *(_DWORD *)a1 = result;
    }
  }
  return result;
}

