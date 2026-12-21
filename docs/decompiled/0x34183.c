// sub_34183 @ 0x34183 size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __usercall sub_34183(unsigned __int8 a1@<al>, unsigned __int8 a2@<bl>, _BYTE *a3@<esi>)
{
  if ( a2 != 0 )
  {
    if ( a3[46] != 0 && a1 >= a3[15] && a1 <= a3[16] && a2 >= a3[102] && a2 <= a3[103] )
    {
      byte_F4598 = 0;
      byte_F4589 = a1;
      byte_F4588 = a1;
      byte_F458A = a2;
      if ( a3[7] != 0 )
      {
        sub_3A916(a3, &byte_F4588);
      }
      else if ( a3[5] == 1 )
      {
        sub_36D41(a3, &byte_F4588);
      }
      else
      {
        sub_3A4F8(a3, &byte_F4588);
      }
      if ( a3[284] != 0 )
        nullsub_7((unsigned __int8)a3[220], a2);
    }
  }
  else
  {
    sub_34131(a3, a1, 0);
  }
}

