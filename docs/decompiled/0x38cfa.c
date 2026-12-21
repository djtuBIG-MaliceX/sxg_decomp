// sub_38CFA @ 0x38cfa size 0xd3
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_38CFA(char a1)
{
  void *v1; // ecx
  void *v2; // ecx
  void *v3; // ecx

  sub_3F075(255, 1);
  sub_37F66(0);
  sub_37F66(1);
  sub_37F66(2);
  sub_38240(v1, 0);
  sub_38240(v2, 1u);
  sub_38240(v3, 2u);
  nullsub_8();
  sub_32DF3();
  sub_32E67();
  sub_32EB4();
  byte_F4676 = 1;
  sub_3F090();
  if ( a1 != -1 )
    sub_38BE3();
  sub_3F0AC(0, 252);
  sub_3F0AC(1, 252);
  sub_3F0AC(2, 252);
  nullsub_8();
  sub_3F37D(0);
  sub_3F37D(1);
  sub_3F37D(2);
  sub_3F0AC(3, 253);
  byte_F4676 = 0;
  sub_3F090();
  sub_39036();
  sub_32ECD();
  sub_32F0D();
  sub_32F35();
  return sub_3F075(255, 0);
}

