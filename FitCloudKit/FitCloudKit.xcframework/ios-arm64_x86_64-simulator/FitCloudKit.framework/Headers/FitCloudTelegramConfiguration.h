#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Immutable Telegram app credentials for the optional chat integration.
@interface FitCloudTelegramConfiguration : NSObject

/// Returns nil unless apiID is in 1...2147483647 and apiHash contains exactly
/// 32 hexadecimal characters. This checks the format only, without logging in.
- (nullable instancetype)initWithAPIID:(NSInteger)apiID
                               apiHash:(NSString *)apiHash NS_SWIFT_NAME(init(apiID:apiHash:));
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
