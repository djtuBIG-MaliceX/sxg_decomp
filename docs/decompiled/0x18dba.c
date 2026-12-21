// sub_18DBA @ 0x18dba size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_18DBA(float *a1, int a2, int a3, int a4, int a5, int a6)
{
  float *v6; // esi

  v6 = a1;
  if ( a4 != 4 )
  {
    v6 = flt_C55C0;
    sub_18D3F(a3, a4, a1, dword_C75E0, flt_C55C0);
  }
  return sub_18C7D((int)v6, a2, a3, a5, a6);
}

