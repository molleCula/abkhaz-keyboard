/* Standard US-keyboard scan code and key name tables, taken from the MSKLC 1.4 build of Apswa 02. */

static USHORT vsc_to_vk[] = {
    0x00FF, 0x001B, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038,
    0x0039, 0x0030, 0x00BD, 0x00BB, 0x0008, 0x0009, 0x0051, 0x0057, 0x0045, 0x0052,
    0x0054, 0x0059, 0x0055, 0x0049, 0x004F, 0x0050, 0x00DB, 0x00DD, 0x000D, 0x00A2,
    0x0041, 0x0053, 0x0044, 0x0046, 0x0047, 0x0048, 0x004A, 0x004B, 0x004C, 0x00BA,
    0x00DE, 0x00C0, 0x00A0, 0x00DC, 0x005A, 0x0058, 0x0043, 0x0056, 0x0042, 0x004E,
    0x004D, 0x00BC, 0x00BE, 0x00BF, 0x01A1, 0x026A, 0x00A4, 0x0020, 0x0014, 0x0070,
    0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x0390,
    0x0291, 0x0C24, 0x0C26, 0x0C21, 0x006D, 0x0C25, 0x0C0C, 0x0C27, 0x006B, 0x0C23,
    0x0C28, 0x0C22, 0x0C2D, 0x0C2E, 0x002C, 0x00FF, 0x00E2, 0x007A, 0x007B, 0x000C,
    0x00EE, 0x00F1, 0x00EA, 0x00F9, 0x00F5, 0x00F3, 0x00FF, 0x00FF, 0x00FB, 0x002F,
    0x007C, 0x007D, 0x007E, 0x007F, 0x0080, 0x0081, 0x0082, 0x0083, 0x0084, 0x0085,
    0x0086, 0x00ED, 0x00FF, 0x00E9, 0x00FF, 0x00C1, 0x00FF, 0x00FF, 0x0087, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00EB, 0x0009, 0x00FF, 0x00C2,
};

static VSC_VK vsc_to_vk_e0[] = {
    { 0x10, 0x01B1 },
    { 0x19, 0x01B0 },
    { 0x1D, 0x01A3 },
    { 0x20, 0x01AD },
    { 0x21, 0x01B7 },
    { 0x22, 0x01B3 },
    { 0x24, 0x01B2 },
    { 0x2E, 0x01AE },
    { 0x30, 0x01AF },
    { 0x32, 0x01AC },
    { 0x35, 0x016F },
    { 0x37, 0x012C },
    { 0x38, 0x01A5 },
    { 0x47, 0x0124 },
    { 0x48, 0x0126 },
    { 0x49, 0x0121 },
    { 0x4B, 0x0125 },
    { 0x4D, 0x0127 },
    { 0x4F, 0x0123 },
    { 0x50, 0x0128 },
    { 0x51, 0x0122 },
    { 0x52, 0x012D },
    { 0x53, 0x012E },
    { 0x5B, 0x015B },
    { 0x5C, 0x015C },
    { 0x5D, 0x015D },
    { 0x5F, 0x015F },
    { 0x65, 0x01AA },
    { 0x66, 0x01AB },
    { 0x67, 0x01A8 },
    { 0x68, 0x01A9 },
    { 0x69, 0x01A7 },
    { 0x6A, 0x01A6 },
    { 0x6B, 0x01B6 },
    { 0x6C, 0x01B4 },
    { 0x6D, 0x01B5 },
    { 0x1C, 0x010D },
    { 0x46, 0x0103 },
    { 0, 0 }
};

static VSC_VK vsc_to_vk_e1[] = {
    { 0x1D, 0x0013 },
    { 0, 0 }
};

static WCHAR key_names_01[] = L"Esc";
static WCHAR key_names_0e[] = L"Backspace";
static WCHAR key_names_0f[] = L"Tab";
static WCHAR key_names_1c[] = L"Enter";
static WCHAR key_names_1d[] = L"Ctrl";
static WCHAR key_names_2a[] = L"Shift";
static WCHAR key_names_36[] = L"Right Shift";
static WCHAR key_names_37[] = L"Num *";
static WCHAR key_names_38[] = L"Alt";
static WCHAR key_names_39[] = L"Space";
static WCHAR key_names_3a[] = L"Caps Lock";
static WCHAR key_names_3b[] = L"F1";
static WCHAR key_names_3c[] = L"F2";
static WCHAR key_names_3d[] = L"F3";
static WCHAR key_names_3e[] = L"F4";
static WCHAR key_names_3f[] = L"F5";
static WCHAR key_names_40[] = L"F6";
static WCHAR key_names_41[] = L"F7";
static WCHAR key_names_42[] = L"F8";
static WCHAR key_names_43[] = L"F9";
static WCHAR key_names_44[] = L"F10";
static WCHAR key_names_45[] = L"Pause";
static WCHAR key_names_46[] = L"Scroll Lock";
static WCHAR key_names_47[] = L"Num 7";
static WCHAR key_names_48[] = L"Num 8";
static WCHAR key_names_49[] = L"Num 9";
static WCHAR key_names_4a[] = L"Num -";
static WCHAR key_names_4b[] = L"Num 4";
static WCHAR key_names_4c[] = L"Num 5";
static WCHAR key_names_4d[] = L"Num 6";
static WCHAR key_names_4e[] = L"Num +";
static WCHAR key_names_4f[] = L"Num 1";
static WCHAR key_names_50[] = L"Num 2";
static WCHAR key_names_51[] = L"Num 3";
static WCHAR key_names_52[] = L"Num 0";
static WCHAR key_names_53[] = L"Num Del";
static WCHAR key_names_54[] = L"Sys Req";
static WCHAR key_names_57[] = L"F11";
static WCHAR key_names_58[] = L"F12";
static WCHAR key_names_7c[] = L"F13";
static WCHAR key_names_7d[] = L"F14";
static WCHAR key_names_7e[] = L"F15";
static WCHAR key_names_7f[] = L"F16";
static WCHAR key_names_80[] = L"F17";
static WCHAR key_names_81[] = L"F18";
static WCHAR key_names_82[] = L"F19";
static WCHAR key_names_83[] = L"F20";
static WCHAR key_names_84[] = L"F21";
static WCHAR key_names_85[] = L"F22";
static WCHAR key_names_86[] = L"F23";
static WCHAR key_names_87[] = L"F24";
static VSC_LPWSTR key_names[] = {
    { 0x01, PTR(key_names_01) },
    { 0x0E, PTR(key_names_0e) },
    { 0x0F, PTR(key_names_0f) },
    { 0x1C, PTR(key_names_1c) },
    { 0x1D, PTR(key_names_1d) },
    { 0x2A, PTR(key_names_2a) },
    { 0x36, PTR(key_names_36) },
    { 0x37, PTR(key_names_37) },
    { 0x38, PTR(key_names_38) },
    { 0x39, PTR(key_names_39) },
    { 0x3A, PTR(key_names_3a) },
    { 0x3B, PTR(key_names_3b) },
    { 0x3C, PTR(key_names_3c) },
    { 0x3D, PTR(key_names_3d) },
    { 0x3E, PTR(key_names_3e) },
    { 0x3F, PTR(key_names_3f) },
    { 0x40, PTR(key_names_40) },
    { 0x41, PTR(key_names_41) },
    { 0x42, PTR(key_names_42) },
    { 0x43, PTR(key_names_43) },
    { 0x44, PTR(key_names_44) },
    { 0x45, PTR(key_names_45) },
    { 0x46, PTR(key_names_46) },
    { 0x47, PTR(key_names_47) },
    { 0x48, PTR(key_names_48) },
    { 0x49, PTR(key_names_49) },
    { 0x4A, PTR(key_names_4a) },
    { 0x4B, PTR(key_names_4b) },
    { 0x4C, PTR(key_names_4c) },
    { 0x4D, PTR(key_names_4d) },
    { 0x4E, PTR(key_names_4e) },
    { 0x4F, PTR(key_names_4f) },
    { 0x50, PTR(key_names_50) },
    { 0x51, PTR(key_names_51) },
    { 0x52, PTR(key_names_52) },
    { 0x53, PTR(key_names_53) },
    { 0x54, PTR(key_names_54) },
    { 0x57, PTR(key_names_57) },
    { 0x58, PTR(key_names_58) },
    { 0x7C, PTR(key_names_7c) },
    { 0x7D, PTR(key_names_7d) },
    { 0x7E, PTR(key_names_7e) },
    { 0x7F, PTR(key_names_7f) },
    { 0x80, PTR(key_names_80) },
    { 0x81, PTR(key_names_81) },
    { 0x82, PTR(key_names_82) },
    { 0x83, PTR(key_names_83) },
    { 0x84, PTR(key_names_84) },
    { 0x85, PTR(key_names_85) },
    { 0x86, PTR(key_names_86) },
    { 0x87, PTR(key_names_87) },
    { 0, PTR_NULL }
};

static WCHAR key_names_ext_1c[] = L"Num Enter";
static WCHAR key_names_ext_1d[] = L"Right Ctrl";
static WCHAR key_names_ext_35[] = L"Num /";
static WCHAR key_names_ext_37[] = L"Prnt Scrn";
static WCHAR key_names_ext_38[] = L"Right Alt";
static WCHAR key_names_ext_45[] = L"Num Lock";
static WCHAR key_names_ext_46[] = L"Break";
static WCHAR key_names_ext_47[] = L"Home";
static WCHAR key_names_ext_48[] = L"Up";
static WCHAR key_names_ext_49[] = L"Page Up";
static WCHAR key_names_ext_4b[] = L"Left";
static WCHAR key_names_ext_4d[] = L"Right";
static WCHAR key_names_ext_4f[] = L"End";
static WCHAR key_names_ext_50[] = L"Down";
static WCHAR key_names_ext_51[] = L"Page Down";
static WCHAR key_names_ext_52[] = L"Insert";
static WCHAR key_names_ext_53[] = L"Delete";
static WCHAR key_names_ext_54[] = L"<00>";
static WCHAR key_names_ext_56[] = L"Help";
static WCHAR key_names_ext_5b[] = L"Left Windows";
static WCHAR key_names_ext_5c[] = L"Right Windows";
static WCHAR key_names_ext_5d[] = L"Application";
static VSC_LPWSTR key_names_ext[] = {
    { 0x1C, PTR(key_names_ext_1c) },
    { 0x1D, PTR(key_names_ext_1d) },
    { 0x35, PTR(key_names_ext_35) },
    { 0x37, PTR(key_names_ext_37) },
    { 0x38, PTR(key_names_ext_38) },
    { 0x45, PTR(key_names_ext_45) },
    { 0x46, PTR(key_names_ext_46) },
    { 0x47, PTR(key_names_ext_47) },
    { 0x48, PTR(key_names_ext_48) },
    { 0x49, PTR(key_names_ext_49) },
    { 0x4B, PTR(key_names_ext_4b) },
    { 0x4D, PTR(key_names_ext_4d) },
    { 0x4F, PTR(key_names_ext_4f) },
    { 0x50, PTR(key_names_ext_50) },
    { 0x51, PTR(key_names_ext_51) },
    { 0x52, PTR(key_names_ext_52) },
    { 0x53, PTR(key_names_ext_53) },
    { 0x54, PTR(key_names_ext_54) },
    { 0x56, PTR(key_names_ext_56) },
    { 0x5B, PTR(key_names_ext_5b) },
    { 0x5C, PTR(key_names_ext_5c) },
    { 0x5D, PTR(key_names_ext_5d) },
    { 0, PTR_NULL }
};
