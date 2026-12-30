#import <Foundation/Foundation.h>
#import <FitCloudSocialMessaging/FCSMPlatforms.h>
#import <FitCloudSocialMessaging/FCSMTelegramConfiguration.h>

NS_ASSUME_NONNULL_BEGIN

/// 社交消息插件。以下设置可随时修改，断开重连后仍然有效，App 重新启动后恢复默认值。
@interface FCSMCompanion : NSObject

/// 插件使用的语言和地区，默认跟随当前 App 的本地化语言。
///
/// 可随时设置。传入 nil 恢复跟随 App，读取时始终返回实际使用的 locale。
/// 影响消息占位文本、登录提示、Telegram 本人姓名顺序和新发起的语音识别。
/// 不会更改手表的系统语言，也不会翻译消息正文。
@property(class, atomic, copy, null_resettable) NSLocale *locale;

/// App 允许启用的平台，默认值为 FCSMPlatformsAll。
///
/// 读取此属性可获得 App 最近一次设置的值。插件按设置顺序异步启动或停止客户端。
/// 设备就绪后，插件只启动手表支持且已满足接入条件的平台。
/// 如需等待 App 鉴权，请在初始化 FitCloudKit 前设置为 FCSMPlatformsNone，
/// 鉴权通过后再设置允许的平台。停用平台会停止收发，保留登录凭据。
@property(class, atomic, assign) FCSMPlatforms enabledPlatforms;

/// Telegram 的应用凭据，默认为 nil。设置或更换凭据只影响 Telegram。
///
/// 启用 Telegram 还需在 Xcode 中将 TdJson.xcframework 设为 Embed & Sign。
/// 设为 nil 会停用 Telegram。不使用 Telegram 时无需引入 TdJson.xcframework。
@property(class, atomic, strong, nullable) FCSMTelegramConfiguration *telegramConfiguration;

- (instancetype)init NS_UNAVAILABLE;

+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
