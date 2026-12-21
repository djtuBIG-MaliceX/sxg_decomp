// sub_1052C @ 0x1052c size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1052C(int a1, int a2, int a3, int (__thiscall *a4)(int))
{
  int v4; // edi
  int result; // eax
  int i; // esi

  v4 = a3 * a2 + a1;
  result = a3 - 1;
  if ( a3 - 1 >= 0 )
  {
    for ( i = a3; i != 0; --i )
    {
      v4 -= a2;
      result = a4(v4);
    }
  }
  return result;
}

