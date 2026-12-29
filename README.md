# Quick Tracking iOS A/B 实验 Swift Package

本仓库提供 Quick Tracking A/B 实验 SDK，最低支持 iOS 15.0。SwiftPM 产品和 Swift 模块均为 `QTABTestSDK`。[SwiftPM 包 1.4.7](https://github.com/QuickTrackingSDK/QTABTest-iOS-Package/tree/1.4.7) 包含 A/B 实验 SDK `1.4.7`，并通过 HTTPS 拉取 QTCommon。

> **已有项目升级**　原 SwiftPM 包 `1.4.7` 和 `1.4.8` 均包含 SDK `1.4.6`。本次更新了 `1.4.7` 标签并移除了 `1.4.8` 标签。请检查项目的版本约束和 `Package.resolved`，重新解析后核对锁定的提交与当前 `1.4.7` 标签一致。

## 在 Xcode 接入

1. 在 **File → Add Package Dependencies…** 中添加 `https://github.com/QuickTrackingSDK/QTABTest-iOS-Package.git`，选择 **Exact Version** `1.4.7`，并将 `QTABTestSDK` 产品添加到 App target。
2. 用同样方式添加 `https://github.com/QuickTrackingSDK/QTCommon-iOS-Package.git`，建议选择 **Exact Version** `1.10.8`，并将 `QTCommonSDK` 产品添加到 App target。已有 App 也可选择 `1.10.6` 或 `1.10.7`。ABTest 包的 QTCommon 依赖范围为 `1.10.6..<1.10.9`，两个产品共用同一份 QTCommon。 [QTCommon 接入说明](https://github.com/QuickTrackingSDK/QTCommon-iOS-Package)
3. 在该 App target 的 **Build Settings → Other Linker Flags** 中保留 `$(inherited)` 和已有参数，为所用构建配置添加 `-ObjC`，以链接 SDK 的 Objective-C 分类。

## 在 Swift 中初始化

应用确认用户已同意隐私协议后，先设置 QTCommon 收数域名并同步初始化 QTCommon，再启动 A/B 实验 SDK。`experimentURL` 使用 Quick Tracking 为 App 提供的完整实验分流 URL。 [A/B 实验 iOS SDK 接入说明](https://help.aliyun.com/zh/document_detail/2865413.html)

同时使用 APM 时，把 APM 配置放在这次 QTCommon 初始化之前，初始化返回后再启动 A/B 实验。 [APM 接入说明](https://github.com/QuickTrackingSDK/QTAPM-iOS-Package)

> **身份切换注意事项**　登录、切换账号或登出后立即取组，可能返回默认值或旧身份的分组，旧组曝光也可能记到新身份名下。请等身份切换和实验刷新完成后再取组。

```swift
import QTCommon
import QTABTestSDK

func startABTest(
    hasPrivacyConsent: Bool,
    appKey: String,
    primaryDomain: String,
    experimentURL: String
) {
    guard hasPrivacyConsent else { return }
    QTConfigure.setCustomDomain(primaryDomain, standbyDomain: "")
    QTConfigure.initWithAppkey(appKey, channel: "App Store")
    let options = QTABTestConfigOptions(url: experimentURL)
    QTABTest.start(with: options)
}
```
