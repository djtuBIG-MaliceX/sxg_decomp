// sub_356C5 @ 0x356c5 size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_356C5()
{
  unsigned __int16 v0; // di
  int *v1; // esi
  int result; // eax

  v0 = 0;
  v1 = dword_F45E0;
  do
  {
    result = sub_317DB(8, v0, *v1);
    *v1 = 0;
    v0 += 32;
    ++v1;
  }
  while ( v0 < 0x200u );
  return result;
}

