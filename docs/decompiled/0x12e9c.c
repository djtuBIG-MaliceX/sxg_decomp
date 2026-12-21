// sub_12E9C @ 0x12e9c size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12E9C(_DWORD *a1, int a2)
{
  int result; // eax
  _DWORD *v3; // ecx

  result = sub_12908(a1, 4u, 0);
  if ( result >= 0 )
  {
    v3 = (_DWORD *)a1[8];
    a1[7] = 4;
    *v3 = a2;
  }
  return result;
}

