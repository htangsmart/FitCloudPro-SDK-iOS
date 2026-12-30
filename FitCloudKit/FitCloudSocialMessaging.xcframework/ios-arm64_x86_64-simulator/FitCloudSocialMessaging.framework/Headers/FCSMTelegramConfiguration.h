#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Telegram 的应用配置。这里填写 App 的信息，无需填写用户的手机号或密码。
@interface FCSMTelegramConfiguration : NSObject

/// 创建 Telegram 配置。此方法只检查格式，不连接 Telegram 服务器。
///
/// @param apiID Telegram 为你的 App 分配的 API ID，取值范围为 1 至 2147483647。
/// @param apiHash 与 API ID 配套的 API Hash，由 32 个十六进制字符组成。
/// @return 格式正确时返回配置对象，否则返回 nil。
- (nullable instancetype)initWithAPIID:(NSInteger)apiID
                               apiHash:(NSString *)apiHash NS_SWIFT_NAME(init(apiID:apiHash:));

- (instancetype)init NS_UNAVAILABLE;

+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
