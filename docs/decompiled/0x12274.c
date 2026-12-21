// sub_12274 @ 0x12274 size 0x13
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __stdcall sub_12274(PVOID Object)
{
  return KeWaitForSingleObject(Object, Executive, 0, 0, nullptr);
}

