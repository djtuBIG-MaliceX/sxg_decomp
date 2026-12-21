// sub_353F7 @ 0x353f7 size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_353F7@<eax>(int a1@<ecx>, unsigned __int8 *a2@<edi>, _BYTE *a3@<esi>)
{
  bool v3; // zf

  v3 = a3[5] == 0;
  a3[106] = (__int16)(16 * (a2[66] - 64)) * (__int16)(*(unsigned __int8 *)(a1 + 1) - a2[67]) / 256;
  if ( v3 || a3[139] != 0 )
  {
    byte_F45C9 = -2 * (a2[73] + 1);
    a3[112] = -2 * (a2[74] + 1);
  }
  else
  {
    sub_3C6CC(a3, a2);
  }
  if ( (unsigned __int8)byte_F45C9 > a3[112] )
    a3[113] = -1;
  if ( a3[3] != 0 )
    return sub_3C429(a3, a2);
  else
    return sub_3C394(a3, a2);
}

