#include "Descriptors.h"

/* USB descriptors presented to the host on enumeration: one device/configuration pair per
 * supported controller protocol, so the host sees the correct product string, VID/PID and
 * HID report layout for the attached controller.
 */

/* Descriptor generator macros. The four supported controllers share identical descriptor
 * structure; only the Product ID (device descriptor) and the report descriptor it points
 * at (configuration descriptor) differ, so both are parameterized here rather than repeated. */
#define DEVICE_DESC(pid) \
	{ \
		.Header                 = {.Size = sizeof(USB_Descriptor_Device_t), .Type = DTYPE_Device}, \
		.USBSpecification       = VERSION_BCD(1,1,0), \
		.Class                  = USB_CSCP_NoDeviceClass, \
		.SubClass               = USB_CSCP_NoDeviceSubclass, \
		.Protocol               = USB_CSCP_NoDeviceProtocol, \
		.Endpoint0Size           = FIXED_CONTROL_ENDPOINT_SIZE, \
		.VendorID               = 0x04D8, \
		.ProductID              = (pid), \
		.ReleaseNumber           = VERSION_BCD(VERSION_MAJOR,VERSION_MINOR,VERSION_PATCH), \
		.ManufacturerStrIndex   = STRING_ID_Manufacturer, \
		.ProductStrIndex         = STRING_ID_Product, \
		.SerialNumStrIndex       = NO_DESCRIPTOR, \
		.NumberOfConfigurations = FIXED_NUM_CONFIGURATIONS \
	}

#define CONFIG_DESC(report) \
	{ \
		.Config = { \
			.Header = {.Size = sizeof(USB_Descriptor_Configuration_Header_t), .Type = DTYPE_Configuration}, \
			.TotalConfigurationSize = sizeof(USB_Descriptor_Configuration_t), \
			.TotalInterfaces = 1, \
			.ConfigurationNumber = 1, \
			.ConfigurationStrIndex = NO_DESCRIPTOR, \
			.ConfigAttributes = (USB_CONFIG_ATTR_RESERVED | USB_CONFIG_ATTR_SELFPOWERED), \
			.MaxPowerConsumption = USB_CONFIG_POWER_MA(100) \
		}, \
		.HID_Interface = { \
			.Header = {.Size = sizeof(USB_Descriptor_Interface_t), .Type = DTYPE_Interface}, \
			.InterfaceNumber = INTERFACE_ID_Joystick, \
			.AlternateSetting = 0x00, \
			.TotalEndpoints = 1, \
			.Class = HID_CSCP_HIDClass, \
			.SubClass = HID_CSCP_NonBootSubclass, \
			.Protocol = HID_CSCP_NonBootProtocol, \
			.InterfaceStrIndex = NO_DESCRIPTOR \
		}, \
		.HID_JoystickHID = { \
			.Header = {.Size = sizeof(USB_HID_Descriptor_HID_t), .Type = HID_DTYPE_HID}, \
			.HIDSpec = VERSION_BCD(1,1,1), \
			.CountryCode = 0x00, \
			.TotalReportDescriptors = 1, \
			.HIDReportType = HID_DTYPE_Report, \
			.HIDReportLength = sizeof(report) \
		}, \
		.HID_ReportINEndpoint = { \
			.Header = {.Size = sizeof(USB_Descriptor_Endpoint_t), .Type = DTYPE_Endpoint}, \
			.EndpointAddress = NES2USB_EPADDR, \
			.Attributes = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA), \
			.EndpointSize = NES2USB_EPSIZE, \
			.PollingIntervalMS = 0x05 \
		} \
	}

/** HID class report descriptor. This is a special descriptor constructed with values from the
 *  USBIF HID class specification to describe the reports and capabilities of the HID device. This
 *  descriptor is parsed by the host and its contents used to determine what data (and in what encoding)
 *  the device will send, and what it may be sent back from the host. Refer to the HID specification for
 *  more details on HID report descriptors.
 */
/** HID class report descriptor for the NES controller: 8 buttons reported as a bitfield, plus
 *  the 4 directional inputs exposed as two signed axes (-100..100).
 */
const USB_Descriptor_HIDReport_Datatype_t PROGMEM NESJoystickReport[] = {
	HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
	HID_RI_USAGE(8, 0x05), /* Game Pad */
	HID_RI_COLLECTION(8, 0x01), /* Application */
		HID_RI_USAGE_PAGE(8, 0x09), /* Button */
		HID_RI_USAGE_MINIMUM(8, 0x01),
		HID_RI_USAGE_MAXIMUM(8, 0x08),
		HID_RI_LOGICAL_MINIMUM(8, 0x00),
		HID_RI_LOGICAL_MAXIMUM(8, 0x01),
		HID_RI_REPORT_SIZE(8, 0x01),
		HID_RI_REPORT_COUNT(8, 0x08),
		HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
		HID_RI_REPORT_SIZE(8, 0x08),
		HID_RI_REPORT_COUNT(8, 0x01), /* Padding */
		HID_RI_INPUT(8, HID_IOF_CONSTANT),
		HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
		HID_RI_USAGE(8, 0x30), /* Usage X */
		HID_RI_USAGE(8, 0x31), /* Usage Y */
		HID_RI_LOGICAL_MINIMUM(8, -100),
		HID_RI_LOGICAL_MAXIMUM(8, 100),
		HID_RI_REPORT_SIZE(8, 0x08),
		HID_RI_REPORT_COUNT(8, 0x02),
		HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
	HID_RI_END_COLLECTION(0),
};

/** HID class report descriptor for the SNES controller: 12 buttons reported as a bitfield, plus
 *  the 4 directional inputs exposed as two signed axes (-100..100).
 */
const USB_Descriptor_HIDReport_Datatype_t PROGMEM SNESJoystickReport[] = {
	HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
	HID_RI_USAGE(8, 0x05), /* Game Pad */
	HID_RI_COLLECTION(8, 0x01), /* Application */
		HID_RI_USAGE_PAGE(8, 0x09), /* Button */
		HID_RI_USAGE_MINIMUM(8, 0x01),
		HID_RI_USAGE_MAXIMUM(8, 0x08),
		HID_RI_LOGICAL_MINIMUM(8, 0x00),
		HID_RI_LOGICAL_MAXIMUM(8, 0x01),
		HID_RI_REPORT_SIZE(8, 0x01),
		HID_RI_REPORT_COUNT(8, 0x08),
		HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
		HID_RI_REPORT_SIZE(8, 0x08),
		HID_RI_REPORT_COUNT(8, 0x01), /* Padding */
		HID_RI_INPUT(8, HID_IOF_CONSTANT),
		HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
		HID_RI_USAGE(8, 0x30), /* Usage X */
		HID_RI_USAGE(8, 0x31), /* Usage Y */
		HID_RI_LOGICAL_MINIMUM(8, -100),
		HID_RI_LOGICAL_MAXIMUM(8, 100),
		HID_RI_REPORT_SIZE(8, 0x08),
		HID_RI_REPORT_COUNT(8, 0x02),
		HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
	HID_RI_END_COLLECTION(0),
};

/** HID class report descriptor for the N64 controller: 16 buttons reported as a bitfield, plus
 *  the two analog stick axes exposed as signed values (-128..127).
 */
const USB_Descriptor_HIDReport_Datatype_t PROGMEM N64JoystickReport[] = {
	HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
	HID_RI_USAGE(8, 0x05), /* Game Pad */
	HID_RI_COLLECTION(8, 0x01), /* Application */
		HID_RI_USAGE_PAGE(8, 0x09), /* Button */
		HID_RI_LOGICAL_MINIMUM(8, 0x00),
		HID_RI_LOGICAL_MAXIMUM(8, 0x01),
		HID_RI_REPORT_SIZE(8, 0x01),
		HID_RI_REPORT_COUNT(8, 0x0E),
		HID_RI_USAGE_MINIMUM(8, 0x01),
		HID_RI_USAGE_MAXIMUM(8, 0x0E),
		HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
		HID_RI_REPORT_SIZE(8, 0x01),
		HID_RI_REPORT_COUNT(8, 0x02), /* Unused Buttons */
		HID_RI_INPUT(8, HID_IOF_CONSTANT),
		HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
		HID_RI_USAGE(8, 0x30), /* Usage X */
		HID_RI_USAGE(8, 0x31), /* Usage Y */
		HID_RI_LOGICAL_MINIMUM(8, -100),
		HID_RI_LOGICAL_MAXIMUM(8, 100),
		HID_RI_REPORT_SIZE(8, 0x08),
		HID_RI_REPORT_COUNT(8, 0x02),
		HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
	HID_RI_END_COLLECTION(0),
};

/** HID class report descriptor for the GameCube controller: 12 buttons reported as a bitfield,
 *  the two analog stick axes and the two C-stick axes exposed as signed values (-128..127), and
 *  the two analog triggers exposed as unsigned values (0..255).
 */
const USB_Descriptor_HIDReport_Datatype_t PROGMEM GCJoystickReport[] = {
	HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
	HID_RI_USAGE(8, 0x05), /* Game Pad */
	HID_RI_COLLECTION(8, 0x01), /* Application */
		HID_RI_USAGE(8, 0x01), /* Pointer */
		HID_RI_COLLECTION(8, 0x00), /* Physical */
			HID_RI_USAGE_PAGE(8, 0x09), /* Button */
			HID_RI_LOGICAL_MINIMUM(8, 0x00),
			HID_RI_LOGICAL_MAXIMUM(8, 0x01),
			HID_RI_REPORT_SIZE(8, 0x01),
			HID_RI_REPORT_COUNT(8, 0x0C),
			HID_RI_USAGE_MINIMUM(8, 0x01),
			HID_RI_USAGE_MAXIMUM(8, 0x0C),
			HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
			HID_RI_REPORT_SIZE(8, 0x01),
			HID_RI_REPORT_COUNT(8, 0x04), /* Unused Buttons */
			HID_RI_INPUT(8, HID_IOF_CONSTANT),
			HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
			HID_RI_USAGE(8, 0x30), /* Usage X */
			HID_RI_USAGE(8, 0x31), /* Usage Y */
			HID_RI_LOGICAL_MINIMUM(8, -128),
			HID_RI_LOGICAL_MAXIMUM(8, 127),
			HID_RI_REPORT_SIZE(8, 0x08),
			HID_RI_REPORT_COUNT(8, 0x02),
			HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
			HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
			HID_RI_USAGE(8, 0x32), /* Usage Z */
			HID_RI_LOGICAL_MINIMUM(8, 0),
			HID_RI_LOGICAL_MAXIMUM(8, 255),
			HID_RI_REPORT_SIZE(8, 0x08),
			HID_RI_REPORT_COUNT(8, 0x01),
			HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
			HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
			HID_RI_USAGE(8, 0x33), /* Usage Rx */
			HID_RI_USAGE(8, 0x34), /* Usage Ry */
			HID_RI_LOGICAL_MINIMUM(8, -128),
			HID_RI_LOGICAL_MAXIMUM(8, 127),
			HID_RI_REPORT_SIZE(8, 0x08),
			HID_RI_REPORT_COUNT(8, 0x02),
			HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
			HID_RI_USAGE_PAGE(8, 0x01), /* Generic Desktop */
			HID_RI_USAGE(8, 0x35), /* Usage Rz */
			HID_RI_LOGICAL_MINIMUM(8, 0),
			HID_RI_LOGICAL_MAXIMUM(8, 255),
			HID_RI_REPORT_SIZE(8, 0x08),
			HID_RI_REPORT_COUNT(8, 0x01),
			HID_RI_INPUT(8, HID_IOF_DATA | HID_IOF_VARIABLE | HID_IOF_ABSOLUTE),
		HID_RI_END_COLLECTION(0),
	HID_RI_END_COLLECTION(0),
};

/** Device descriptor structure. This descriptor, located in FLASH memory, describes the overall
 *  device characteristics, including the supported USB version, control endpoint size and the
 *  number of device configurations. The descriptor is read out by the USB host when the enumeration
 *  process begins.
 */
const USB_Descriptor_Device_t PROGMEM NESDeviceDescriptor = DEVICE_DESC(0xEBD3);
const USB_Descriptor_Device_t PROGMEM SNESDeviceDescriptor = DEVICE_DESC(0xEBD4);
const USB_Descriptor_Device_t PROGMEM N64DeviceDescriptor = DEVICE_DESC(0xEBD5);
const USB_Descriptor_Device_t PROGMEM GCDeviceDescriptor  = DEVICE_DESC(0xEBD6);

/** Configuration descriptor structure. This descriptor, located in FLASH memory, describes the usage
 *  of the device in one of its supported configurations, including information about any device interfaces
 *  and endpoints. The descriptor is read out by the USB host during the enumeration process when selecting
 *  a configuration so that the host may correctly communicate with the USB device.
 */
const USB_Descriptor_Configuration_t PROGMEM NESConfigurationDescriptor = CONFIG_DESC(NESJoystickReport);
const USB_Descriptor_Configuration_t PROGMEM SNESConfigurationDescriptor = CONFIG_DESC(SNESJoystickReport);
const USB_Descriptor_Configuration_t PROGMEM N64ConfigurationDescriptor = CONFIG_DESC(N64JoystickReport);
const USB_Descriptor_Configuration_t PROGMEM GCConfigurationDescriptor  = CONFIG_DESC(GCJoystickReport);

/** Language descriptor structure. This descriptor, located in FLASH memory, is returned when the host requests
 *  the string descriptor with index 0 (the first index). It is actually an array of 16-bit integers, which indicate
 *  via the language ID table available at USB.org what languages the device supports for its string descriptors.
 */
const USB_Descriptor_String_t PROGMEM LanguageString = USB_STRING_DESCRIPTOR_ARRAY(LANGUAGE_ID_ENG);

/** Manufacturer descriptor string. This is a Unicode string containing the manufacturer's details in human readable
 *  form, and is read out upon request by the host when the appropriate string ID is requested, listed in the Device
 *  Descriptor.
 */
const USB_Descriptor_String_t PROGMEM ManufacturerString = USB_STRING_DESCRIPTOR(L"EricConner.net");

/** Product descriptor string. This is a Unicode string containing the product's details in human readable form,
 *  and is read out upon request by the host when the appropriate string ID is requested, listed in the Device
 *  Descriptor.
 */
const USB_Descriptor_String_t PROGMEM NESProductString = USB_STRING_DESCRIPTOR(L"NES2USB");
const USB_Descriptor_String_t PROGMEM SNESProductString = USB_STRING_DESCRIPTOR(L"SNES2USB");
const USB_Descriptor_String_t PROGMEM N64ProductString = USB_STRING_DESCRIPTOR(L"N642USB");
const USB_Descriptor_String_t PROGMEM GCProductString = USB_STRING_DESCRIPTOR(L"GC2USB");

/** This function is called by the library when in device mode, and must be overridden (see library "USB Descriptors"
 *  documentation) by the application code so that the address and size of a requested descriptor can be given
 *  to the USB library. When the device receives a Get Descriptor request on the control endpoint, this function
 *  is called so that the descriptor details can be passed back and the appropriate descriptor sent back to the
 *  USB host. The descriptor is selected by the type and number carried in wValue; each supported controller
 *  protocol has its own device, configuration and product string descriptors, so the matching one is
 *  returned for the currently attached controller.
 */
uint16_t CALLBACK_USB_GetDescriptor(const uint16_t wValue, const uint16_t wIndex, const void** const DescriptorAddress) {
	const uint8_t DescriptorType = (wValue >> 8);
	const uint8_t DescriptorNumber = (wValue & 0xFF);

	const void* Address = NULL;
	uint16_t Size = NO_DESCRIPTOR;

	switch (DescriptorType) {
		case DTYPE_Device:
			if (thisController == NES) {
				Address = &NESDeviceDescriptor;
			} else if (thisController == SNES) {
				Address = &SNESDeviceDescriptor;
			} else if (thisController == N64) {
				Address = &N64DeviceDescriptor;
			} else if (thisController == GC) {
				Address = &GCDeviceDescriptor;
			}
			Size = sizeof(USB_Descriptor_Device_t);
			break;
		case DTYPE_Configuration:
			if (thisController == NES) {
				Address = &NESConfigurationDescriptor;
			} else if (thisController == SNES) {
				Address = &SNESConfigurationDescriptor;
			} else if (thisController == N64) {
				Address = &N64ConfigurationDescriptor;
			} else if (thisController == GC) {
				Address = &GCConfigurationDescriptor;
			}
			Size = sizeof(USB_Descriptor_Configuration_t);
			break;
		case DTYPE_String:
			switch (DescriptorNumber) {
				case STRING_ID_Language:
					Address = &LanguageString;
					Size = pgm_read_byte(&LanguageString.Header.Size);
					break;
				case STRING_ID_Manufacturer:
					Address = &ManufacturerString;
					Size = pgm_read_byte(&ManufacturerString.Header.Size);
					break;
				case STRING_ID_Product:
					/* Report the product name matching the attached controller protocol. */
					if (thisController == NES) {
						Address = &NESProductString;
						Size = pgm_read_byte(&NESProductString.Header.Size);
					} else if (thisController == SNES) {
						Address = &SNESProductString;
						Size = pgm_read_byte(&SNESProductString.Header.Size);
					} else if (thisController == N64) {
						Address = &N64ProductString;
						Size = pgm_read_byte(&N64ProductString.Header.Size);
					} else if (thisController == GC) {
						Address = &GCProductString;
						Size = pgm_read_byte(&GCProductString.Header.Size);
					}
					break;
			}
			break;
		case DTYPE_HID:
			if (thisController == NES) {
				Address = &NESConfigurationDescriptor.HID_JoystickHID;
			} else if (thisController == SNES) {
				Address = &SNESConfigurationDescriptor.HID_JoystickHID;
			} else if (thisController == N64) {
				Address = &N64ConfigurationDescriptor.HID_JoystickHID;
			} else if (thisController == GC) {
				Address = &GCConfigurationDescriptor.HID_JoystickHID;
			}
			Size = sizeof(USB_HID_Descriptor_HID_t);
			break;
		case DTYPE_Report:
			if (thisController == NES) {
				Address = &NESJoystickReport;
				Size = sizeof(NESJoystickReport);
			} else if (thisController == SNES) {
				Address = &SNESJoystickReport;
				Size = sizeof(SNESJoystickReport);
			} else if (thisController == N64) {
				Address = &N64JoystickReport;
				Size = sizeof(N64JoystickReport);
			} else if (thisController == GC) {
				Address = &GCJoystickReport;
				Size = sizeof(GCJoystickReport);
			}
			break;
	}

	*DescriptorAddress = Address;
	return Size;
}
