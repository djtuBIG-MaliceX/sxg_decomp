// sub_1897C @ 0x1897c size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_1897C()
{
  int result; // eax

  for ( result = 0; result < 5; ++result )
  {
    dword_C75C4[2 * result] = 0;
    dword_C75C0[2 * result] = 0;
  }
  return result;
}

