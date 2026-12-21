// sub_19366 @ 0x19366 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_19366(int a1, int a2, int a3, int a4, unsigned int a5, int a6)
{
  void *v6; // edi

  v6 = (void *)a1;
  if ( a4 != 4 )
  {
    v6 = &unk_C75E8;
    sub_19206(a4, a3, a1, (int)byte_C9628, (int)&unk_C75E8);
  }
  return sub_190A4((int)v6, a2, a3, a5, a6);
}

