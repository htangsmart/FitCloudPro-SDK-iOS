#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN
typedef NS_OPTIONS(NSUInteger, FitCloudChatPlatforms) {
  FitCloudChatPlatformWhatsApp = 1 << 0,
  FitCloudChatPlatformTelegram = 1 << 1,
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
@end
NS_ASSUME_NONNULL_END
