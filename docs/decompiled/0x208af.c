// sub_208AF @ 0x208af size 0x78
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_208AF(int a1, int a2)
{
  sub_27F76(1);
  switch ( a1 )
  {
    case 1:
      sub_20417(a2);
      break;
    case 2:
      sub_2834B(255);
      break;
    case 29:
      if ( dword_CBBA8 != a2 )
      {
        dword_CBBA8 = a2;
        sub_20494(0xFFu, 0x1000000);
      }
      break;
    default:
      if ( dword_CBBA8 == 1 )
        sub_2076B(a2, a1);
      else
        sub_20857(a2, a1);
      break;
  }
  sub_20587();
  sub_27F76(0);
  return 0;
}

