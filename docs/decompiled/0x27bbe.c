// sub_27BBE @ 0x27bbe size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void sub_27BBE()
{
  if ( String1.Buffer != nullptr )
  {
    sub_15EE8(31, nullptr, 0);
    ExFreePool(dword_CEAA4);
    dword_CEAA4 = nullptr;
    RtlFreeUnicodeString(&String1);
    String1.Buffer = nullptr;
  }
}

