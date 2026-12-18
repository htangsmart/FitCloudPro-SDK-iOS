#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN
typedef NS_OPTIONS(NSUInteger, FitCloudChatPlatforms) {
  FitCloudChatPlatformWhatsApp = 1 << 0,
  FitCloudChatPlatformTelegram = 1 << 1,
  FitCloudChatPlatformMax = 1 << 2,
};
/// Optional chat configuration. Configure before FitCloudKit initializes its chat plugin.
/// Default is WhatsApp only. Telegram requires an embedded, signed TdJson.framework.
@interface FitCloudChat : NSObject
+ (BOOL)configurePlatforms:(FitCloudChatPlatforms)platforms
             telegramAPIID:(int32_t)apiID
           telegramAPIHash:(nullable NSString *)apiHash
                     error:(NSError *_Nullable *_Nullable)error;
/// State callbacks run on a background queue. Never include passwords or QR content in logs.
+ (void)setTelegramStateHandler:(nullable void (^)(NSString *state, BOOL needsPassword))handler;
/// Phone-side QR UI is optional; the watch CA request uses the same TDLib session.
/// nil clears an expired QR. Call request after SDK initialization.
+ (void)setTelegramQRCodeHandler:(nullable void (^)(NSString *_Nullable code))handler;
+ (void)requestTelegramLoginQRCode;
+ (void)submitTelegramPassword:(NSString *)password;
+ (void)logOutTelegram;
/// Opt in only for peripherals confirmed to support variable-length CC. Defaults to NO.
/// Configure before the peripheral connects. The identifier is CBPeripheral.identifier.
+ (void)setVariableLengthLoginEnabled:(BOOL)enabled forPeripheral:(NSUUID *)identifier;
/// MAX requires ChatCore 2 and device capability 108. Handlers run on a background queue.
+ (void)setMaxStateHandler:(nullable void (^)(NSString *state, BOOL needsPassword))handler;
+ (void)setMaxQRCodeHandler:(nullable void (^)(NSString *_Nullable code))handler;
+ (void)requestMaxLoginQRCode;
+ (void)submitMaxPassword:(NSString *)password;
+ (void)logOutMax;
@end
NS_ASSUME_NONNULL_END
