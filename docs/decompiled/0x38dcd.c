// sub_38DCD @ 0x38dcd size 0x42
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __userpurge sub_38DCD(unsigned __int16 *a1@<edx>, unsigned __int16 a2@<si>, __int16 a3)
{
  unsigned __int16 v3; // cx
  unsigned __int16 v4; // ax
  __int16 v5; // ax
  __int16 v6; // cx

  v3 = *a1;
  if ( *a1 != a2 )
  {
    v4 = v3 - a2;
    if ( (__int16)(v3 - a2) < 0 )
      v4 = a2 - v3;
    if ( v4 >= 8u )
    {
      if ( v3 >= a2 )
        v6 = v3 - 8;
      else
        v6 = v3 + 8;
      v5 = v6;
      *a1 = v6;
    }
    else
    {
      *a1 = a2;
      v5 = a2;
    }
    sub_3F333(a3, v5);
  }
}

