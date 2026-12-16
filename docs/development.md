# 开发指南

## 当前阶段

项目当前版本为 `v1.1.0`。已落地能力如下：

当前实现与完整产品基线之间的差距统一记录在根目录 README 的
限制说明及[发布检查清单](./release-checklist.md)，本节只描述已落地能力。

- EUI-NEO v0.6.7 应用骨架。

- 上方多行原始输入。
- 严格 JSON 格式化及行列错误信息。
- MongoDB Shell/BSON 使用独立的非执行转换器：完整输入必须是 JSON 结构，只替换
  `NumberInt`/`Int32`、`NumberLong`/`Long`、`Double`、`NumberDecimal`/`Decimal128`、
  `ObjectId` 及其 `createFromBase64`/`createFromHexString` 工厂形式、
  `ISODate`/`Date`、`UUID`、`Timestamp`、`BinData`、`HexData`、
  `Binary.createFromBase64`/`Binary.createFromHexString`、`BSONRegExp`、单参数 `Code`、
  `MinKey` 与 `MaxKey` 白名单构造器，并输出 MongoDB Extended JSON；`Code` 不执行且
  暂不接受 scope 对象；参数支持 Mongo Shell 常见单引号，
  `NumberInt`/`NumberLong`/`Long` 还支持直接整数，但表达式会被拒绝；转换结果复用 JSON 高亮、折叠、搜索与操作。
  对象键可使用 ASCII 标识符形式，普通值可使用单引号字符串；转换完成后仍交给严格
  JSON 解析器验证完整结构，不支持变量引用、运算符或任意函数调用。
  `/pattern/options` 正则字面量只做词法转换，不编译或执行；模式转义按 BSON 语义保留，
  选项限制为 `i/m/s/u/x` 并排序，重复项和 `g` 会返回稳定错误码。
  `BSONRegExp` 同样只做词法转换，接受 BSON 的 `i/l/m/s/u/x` 选项并排序。
  `HexData` 要求完整偶数位十六进制字节，不沿用 mongosh 遇到非法字符时静默截断的行为；
  转换结果与普通 Base64 编码共用同一个字节编码器。
  当前 mongosh 二进制回显使用的 `Binary.createFromBase64` 及手动
  `Binary.createFromHexString` 也会进入同一严格 `$binary` 转换路径。
  ObjectId Base64 工厂必须解码为 12 字节，Hex 工厂必须为 24 位；输出统一转为
  小写 `$oid`，可选 subtype 仅按官方签名校验而不改变 ObjectId 类型。
- XML 自动识别、严格解析、格式化、行列错误和 token 高亮；混合内容不注入语义空白，`DOCTYPE`/`ENTITY` 在解析前拒绝。
- YAML 保守自动识别、规范化、错误行列和 token 高亮；首版采用单文档安全子集，限制 10 MB、128 层和 10 万节点，并拒绝 Directive、Tag、Anchor/Alias。
- TOML 使用固定版本 toml++ 严格解析、规范化、行列错误、专用高亮和章节折叠，支持 JSON 双向转换；JSON `null` 等无 TOML 等价物会明确失败。
- INI/Properties 保守识别和格式化，转换 JSON 时所有值保持字符串；重复键直接报错，避免静默覆盖。
- HTML Entity 与 Hex 支持手动编码和明确特征下的自动解码；纯哈希不按 Hex 自动处理。整数和时间戳的单位、范围与字节序规则见[数字工具](number-tools.md)。
- JSON → YAML、YAML → JSON 类型安全转换，以及 JSON ↔ XML 转换。JSON → XML 使用固定映射：数组项使用 `<item>`，非法元素键名使用 `<entry key="…">`；XML → JSON 保留根节点，属性使用 `@` 前缀，元素文本使用 `#text`，同名子节点转为数组，混合内容按顺序写入 `#content`。
- JSON Escape/Unescape 动态操作：普通 JSON 提供 Escape；合法 JSON 字符串内嵌 JSON，或 `{\"key\":...}` 原始转义形式会自动识别、仅反转义一层并格式化。
- JSON → CSV：对象数组合并字段为表头，缺失值留空；嵌套结构以紧凑 JSON 单元格保存并按 CSV 规则转义，结果直接进入 Table 预览。
- 下方只读虚拟行结果视图、行号和 JSON token 高亮。
- 文本与 CSV 搜索支持匹配计数、上下跳转、大小写敏感和正则模式；无效正则显示本地化错误。文本结果和 CSV 单元格均按每次命中的精确字符范围绘制高亮，不再整行或整格着色，并以更强颜色区分当前命中。
- 只读结果的鼠标按字符跨行选择、贴合文字的选区高亮、`Cmd/Ctrl+A`、`Cmd/Ctrl+C` 和工具栏复制；左侧行号不劫持为整行选择，大选区字节统计采用零拷贝计算，跨屏拖选按文档绝对滚动位置定位。
- 项目自有 `RichTextView` 只读富文本控件：集中管理 token 分段着色、虚拟行、搜索背景、窗口缩放坐标、选择与复制；支持双击选择英文/中文单词、三击选择整行，页面层不再给每个虚拟行绑定选择手势。
- JSON 对象/数组、XML 多行元素和 YAML 缩进块支持行号槽折叠，使用带边框的小方形 `-`（展开）和 `+`（收起）控件；结果区获得焦点后，左/右方向键可收起/展开当前视口的第一个可折叠节点。折叠只改变可见行映射，不修改格式化结果。搜索跳转会展开包含当前命中的折叠区间，全选与复制仍基于完整原文。
- 搜索、匹配跳转、匹配数量和复制集中在窗口底栏；顶部仅保留标题、主题与清空等应用级操作。
- 多语言 i18n 已覆盖简体中文、繁體中文、English、日本語、한국어、Español、Français、Deutsch、Português、Русский；语言下拉项使用各自母语名称，“跟随系统”按当前生效语言显示，选择结果本地持久化。主题图标、语言下拉和清空入口右对齐放置在窗口右上角。
- CRC32、MD5、SHA-1、SHA-256、SHA-384、SHA-512 与 HMAC 已完成，支持 Hex/Base64 输出；
  CRC32 使用内置 IEEE 实现且明确标记为非密码学校验和，HMAC 仍只接受密码学哈希；
  macOS 使用 CommonCrypto、Windows 使用 CNG/BCrypt，无额外运行时依赖。HMAC 密钥
  仅保存在当前进程内存，MD5/SHA-1 明确标记为弱算法。
- 自动检测与手动类型覆盖：可强制按 JSON、MongoDB、XML、YAML、CSV、Base64、URL Decode 或纯文本处理，且不修改原文；JSON、MongoDB Shell、Base64、URL Encode 检测及单层解码处理链已接入。
- JWT 三段式 Base64URL 自动识别：只读展示并高亮 Header、Payload 和原始 Signature；明确标记签名未验证，claims 可直接搜索和复制。
- Base64 二进制安全摘要（字节数与 Hex 预览），避免把二进制直接渲染为乱码；
  导出按钮和 `Cmd/Ctrl+S` 会在该状态下保存原始字节。PNG、JPEG、GIF、WebP、
  WAV、PDF、ZIP、Gzip、7-Zip、RAR 和 SQLite 会按魔数显示类型并建议匹配扩展名，
  未知格式安全回退为 `.bin`。
- Base64 解码和 HMAC Base64 密钥均接受标准 `+/` 或 URL-safe `-_` 字母表，
  但拒绝在同一输入内混用两套字母表；空白、合法省略填充与尾部位仍按规范校验。
- Base64 Data URL 仅在元数据最后一个标记为 `;base64` 时识别，文本和二进制均只
  自动解码一层；非 Base64 Data URL 保持普通文本，二进制继续使用魔数预览与导出。
  PNG/JPEG 预览在后台直接读取可导出的原始字节，不再构造第二份 Base64 字符串；
  绘制时只传递本次预览的标识，像素就绪后原位替换占位提示。
- CSV 自动分隔符检测（逗号、Tab、分号、竖线）、手动分隔符覆盖、RFC 风格引号/多行字段解析、Table 预览和 TSV 复制。
- CSV 专用只读虚拟表格：支持“首行为表头”开关；关闭时生成 Column 1/2… 列名并把首行作为数据。表格仅组合当前可见的行列，支持横纵滚动、单元格点击选择、单元格复制，以及搜索后定位并高亮具体行列。
- 原文和只读结果之间的上下文操作带：类型、默认动作、类型专属动作、通用动作依次排列；类型专属 Decode 与通用 Encode 使用独立稳定 ID。
- System/Light/Dark 三态主题：默认跟随系统，手动覆盖会持久化；两套语法和状态配色独立适配。
- 字体分层：macOS UI 通过 CoreText 使用系统苹方，Windows 使用微软雅黑；格式化输入、只读结果和 CSV 数据在 macOS 使用 SF Mono、Windows 使用 Cascadia Mono，并保留平台回退链。UI/代码字号分别调优，文本测量与绘制使用同一代码字体。
- 按钮字号单独放大并通过实际窗口截图复核：顶部设置按钮为 19–20 pt、主要格式操作约 20 pt、摘要入口 19 pt、底部复制 18 pt；同步增加按钮高度与必要宽度，不联动放大状态栏和数据内容，避免压缩编辑区域。
- 中间操作条采用紧凑工具项布局：按钮高度 30 pt、缩短水平留白并增加项间距；摘要入口保持透明普通态，通过 `▸/▾` 表达摘要与 HMAC 面板的收起和展开，避免与转换操作的选中态混淆。
- HMAC 面板支持原始输入/当前结果来源和 UTF-8、Hex、Base64 密钥编码；密钥默认遮罩，替换或清空密钥、关闭 HMAC/摘要面板以及清空应用时，都会通过不可优化掉的安全写入擦除应用副本、解码临时值、组件文本及撤销/重做快照。
- 自动解码仍严格限制为一层；若当前结果仍是明确的 Base64、URL、Unicode 编码或转义 JSON，操作条显示“再解一层”，并在状态栏保留处理链。
- Unicode Escape 支持合法 `\uXXXX`、emoji 代理对和嵌套反转义；仅在存在明确合法序列时自动处理，并同样遵守每次一层。
- 操作条类型标签使用 18 pt，摘要/HMAC 展开行的分组标签使用 17 pt；两行左内边距统一为 16 pt，避免标签贴近容器边框。
- 输入变化采用 180 ms 防抖并在后台完成检测、转换、CSV 解析和高亮文档构建；新任务会取消旧任务，避免过期结果覆盖当前输入。
- 结果搜索采用 100 ms 防抖和可取消后台任务；CSV 搜索按行检查取消状态，连续输入不会让旧搜索覆盖新结果。
- 文件打开、结果导出和剪贴板复制的同步边界捕获标准及未知异常，失败时只更新简洁
  状态与详情；复制/导出完整富文本直接引用只读文档，不再先复制整份大结果。
- 手动粘贴超过 10 MiB 时暂停自动处理，并使用轻量只读提示代替构建超长输入控件；
  用户可明确选择“仍然处理”或清空，阈值边界由应用处理测试覆盖。
- 1 MiB 以上输入使用 UTF-8 安全的 16 KiB 分页编辑器，避开 EUI 编辑器对整份超长
  单行的全量文本测量；每页保留原生选择、IME 与撤销，编辑后按稳定页边界替换完整
  输入的对应区间。单次粘贴令当前页超过 64 KiB 时会自动重新分页，防止编辑页本身
  再次膨胀。页内普通复制只复制当前选区，分页栏另有“复制完整输入”图标和 tooltip；
  后台处理、搜索模型、整份复制和导出仍保留全部字节。只读结果按 UTF-8 边界分段测量，
  搜索定位到对应片段；拖动水平滚动条或聚焦后按 Shift+←/→ 按字符横移，底层文档不截断。
- 文本、CSV 搜索至多保留 10,000 条匹配；超过时计数带 `+`。PCRE2 使用 UTF/UCP，
  单次查询共享 1 秒预算，在匹配间及自动回调处检查取消与截止时间，不保证硬实时中断。
  模式上限 4096 字节，匹配限制 100 万步，深度 1000，匹配堆预算 8 MiB。
- CSV 自动检测要求每行列数一致；单列数据请指定 CSV。导出时会引用包含分号、竖线
  和制表符的字段，避免再次打开时切错列。JSON 转表格遇到重复列名直接报错。
- JSON/XML 格式化输出上限为 64 MiB；XML 树上限为 128 层、50 万节点。
  CSV 表格限制为 400 万个单元格；仅复制整表使用 TSV，导出和结果摘要使用 CSV。
- CSV 超长单元格只渲染安全截断预览（换行显示为 `↵`），选择复制与整表 TSV 仍使用完整数据；横纵滚动条轨道支持点击跳转。
- 独立于 UI 的核心测试与 10 MB 基准程序。
- 自动检测回归语料位于 `tests/fixtures/detection-v1.tsv`，覆盖合法、非法、
  冲突与常见误判边界；新增或修复检测规则时必须同时补充样例。
- `zeus_detection_report` 对同一版本化语料输出精确匹配率、可识别内容召回率、
  纯文本特异度、错误保留率和类型覆盖；报告同时要求至少 50 个总样例、25 个
  可识别内容样例和 20 个纯文本负样例，避免通过删减难例维持分数。
- `Cmd/Ctrl+F` 可直接聚焦底部结果搜索，`Cmd/Ctrl+O` 打开文件，
  `Cmd/Ctrl+S` 导出当前结果；`Esc` 按“最上层优先”关闭关于窗口、下拉列表或
  摘要/HMAC 面板。
- 顶部原生文件入口和 GLFW 单文件拖放只读取用户主动选择的 UTF-8 文本；支持 BOM、10 MB 上限和结果导出，不持久化路径或最近文件。
- 内置处理能力由静态注册表统一声明；应用状态、操作栏和后台处理使用
  `json.minify` 等稳定 ID，不再依赖位置数字。边界和约束见
  [ADR 002](./adr/002-processing-registry.md)。
- 核心显式处理模式按结构化格式、互转、编码解码和文本变换注册到函数处理器；
  自动检测保持独立的有序保守管线。核心注册项也是稳定操作 ID 的唯一来源，应用操作项
  只引用处理模式；手动指定输入类型时直接执行对应处理器，不再先做一次自动检测；编译期
  检查保证每个非 Auto 模式及非空唯一 ID 恰好注册一次。
- 每种内容类型的完整名称、操作栏短名称、高亮语法和默认导出扩展名由同一份
  `ContentDefinition` 提供；新增类型时编译期完整性检查会要求同步登记元数据。
- 处理结果分别记录输入识别类型与实际输出类型。例如 Base64 解出 JSON 时操作栏仍按
  Base64 来源提供操作，结果则按 JSON 高亮并建议 `.json` 导出。
- 结果不再保存独立的 `structured`/`tabular` 布尔标记；高亮与表格展示完全由已注册的
  输出类型决定，避免类型与展示标记互相矛盾。
- `zeus-tools-cli` 复用同一处理服务与静态 ID 注册表，支持 stdin/单文件输入和 stdout
  输出；命令行路径不构建 UI 高亮文档，诊断写入 stderr，并保持 10 MiB 输入上限。

### 2026-08-13 基准结果

测试设备为当前 Apple Silicon 开发机，Debug 构建，数据为程序生成的扁平对象数组：

| 输入 | JSON 格式化 | 高亮文档构建 | 普通文本搜索 | 合计 |
| ---: | ---: | ---: | ---: | ---: |
| 1 MB | 16 ms | 106 ms | 7 ms | 129 ms |
| 10 MB | 182 ms | 1084 ms | 92 ms | 1358 ms |

10 MB 核心处理已低于 2 秒目标。该数据不包括 EUI 输入控件、GPU 首屏渲染和内存峰值，不能替代完整端到端性能结论。

同一开发机新增 10 MB CSV 基准（98,103 行、7 列）：解析约 46 ms，遍历全部单元格搜索约 10 ms。该结果验证核心解析和搜索余量，仍不包含输入控件、内存峰值与 GPU 交互耗时。

### 2026-08-15 应用处理管线基准

新增基准通过桌面应用实际共用的 `processing::analyze` 路径，覆盖自动检测/手动类型、
注册动作、格式化、JSON 高亮文档或 CSV 表格模型构建以及精确搜索。当前 Apple Silicon
开发机 Debug 构建的 10 MiB 合成数据结果：

| 类型 | 数据规模 | 分析与展示模型 | 搜索 | 匹配数 |
| --- | ---: | ---: | ---: | ---: |
| JSON | 163,029 个对象 | 1314 ms | 77 ms | 163,029 |
| CSV | 151,384 条数据行、5 列 | 274 ms | 143 ms | 151,384 |

两个场景在同一进程顺序执行时最大常驻内存约 269 MiB。处理服务通过移动结果与 CSV
模型、引用当前显示文本并取消应用状态中的重复结果字符串，将相同基准的峰值内存从
约 299 MiB 降低约 10%。CSV 结果只建立虚拟表格模型，不再重复创建同体量的纯文本
高亮文档；手动类型或分隔符明确时只解析一次，桌面模式也不再保留未显示的 TSV 副本。
该基准已经覆盖完整后台处理服务。另有 10 MiB + 1 byte 文档场景验证
超限提示能在首屏直接显示且不构建 EUI 输入控件。

2026-08-16 在同一台 macOS 开发机以 Debug/OpenGL 构建运行精确 10 MiB 单行 JSON：
窗口首屏约 1.1 秒可用，应用状态显示格式化耗时 227 ms，稳定后的 RSS 约 229,296 KiB
（约 224 MiB）。该场景现使用分页输入编辑器和受限长行绘制，完整结果仍可复制/导出。
页内编辑、选择与撤销已接入 EUI 原生输入模型；分页边界可继续选择，并以全局范围执行
复制、剪切、替换与全选。Windows 10 原生复验仍未完成，因此完整 UI 端到端验收保持
未完成。整机峰值采样与 Windows 11 原生验证结果见下文。

2026-08-27 在 macOS 开发机使用 UTF-8 JSON 验证中文、日文、韩文、emoji 和分解形式
`e + U+0301` 的文件输入、解析、高亮及字体回退；同时验证全选、复制、剪切、粘贴、
撤销和重做。系统剪贴板逐字节检查保留原始 UTF-8。自动化字符注入不经过 macOS 输入法
候选窗口，因此该结果不代表候选词组合态已验收，后者仍需人工操作系统输入法完成。

同日运行精确 10 MiB CSV（173,715 条数据行、5 列）：窗口直接显示 640 页输入预览和
虚拟表格，应用状态记录分析耗时 262 ms；稳定后 RSS 为 243,424 KiB（约 238 MiB），
CPU 回落到 0%。验收同时修复了 CSV 结果没有高亮文档时被误判为“尚未初始化”、从而
每帧重复启动解析任务的问题。

修复后使用 macOS `sample` 记录整机 Physical footprint：精确 10 MiB JSON 的稳定值/
进程生命周期峰值约为 270.8/510.1 MiB，精确 10 MiB CSV 约为 266.9/506.6 MiB。
两者峰值接近，均包含 EUI/OpenGL 首屏和系统图形资源；采样时 CPU 已回落到空闲。

### 2026-08-16 自动检测质量基线

`detection-v1` 当前包含 57 个确定性回归样例，其中 31 个是可识别格式/编码、25 个是
纯文本负样例、1 个是应保留 XML 类型的无效结构。当前报告结果为：精确匹配
57/57、可识别内容召回率 100%、纯文本特异度 100%、无效输入错误保留率 100%。
新增负样例覆盖 UUID、IPv4/IPv6、ISO 时间、Git SHA、CSS 色值、语义版本、Windows/
Unix 路径、SQL、日志、环境变量、HTTP 头和普通查询串。

这些数字仅代表仓库内固定回归语料，不是对真实世界数据分布的统计推断。后续仍需使用
经过脱敏且获得授权的真实样例建立独立评估集，避免在同一开发语料上调参与评估。

CSV 大数据虚拟滚动、精确搜索定位以及 XML、YAML、摘要/HMAC、Base64、URL Decode 已完成首个可用版本。`v0.2.0` 提供 macOS arm64 DMG 和通过 MinGW-w64 交叉构建的 Windows x64 Portable ZIP，并在两个包中加入 CLI。Windows 11 原生 MinGW/MSVC 构建、启动和 IME 已完成；大文本分页边界连续选择、Tab/Shift+Tab 焦点遍历、按钮键盘激活、下拉框键盘选择与 CSV 方向键导航已接入。下拉框关闭和切换选项后会触发完整重绘，避免弹层残影。macOS AX 桥接已接入，Windows 10、VoiceOver 连续导航与签名/公证仍按发布清单推进。

2026-08-31 从当前 `main` 重新生成 macOS arm64 DMG 与 MinGW-w64 Windows x64
Portable ZIP，两个包均通过 `scripts/check-package.sh`。macOS 验证覆盖应用、CLI、
图标、版本、最低系统声明、运行时资源和许可证；Windows 验证覆盖 PE/VersionInfo、
GUI/CLI、图标、系统依赖、运行时资源和许可证。EUI OpenGL 后端改为在呈现前从保留
缓存保守同步默认帧缓冲，语言下拉框关闭后及后续焦点重绘均未再出现旧弹层残影。

同日评估 macOS Accessibility/AX 桥接：当时 EUI 元素模型只有布局、绘制和交互回调，
尚无语义角色、可访问名称/值或原生动作描述。应用层叠加透明原生控件会复制焦点、
命中和状态同步逻辑，因此没有采用该临时方案。后续实现改为从 DSL 实际布局发布原生
语义代理，并把原生动作送回 EUI 运行时的单一焦点与回调路径。

随后使用系统已安装的“简体拼音”逐键输入 `nihao`，输入区先保持未提交的
`ni'hao` 预编辑文本且结果区为空；按空格选择首个候选后正确提交“你好”，结果区随即
更新。该过程验证了 EUI 文本输入的 macOS IME 组合态、候选选择和提交路径。系统候选
面板属于独立窗口，当前应用级自动化截图不会包含它，因此面板相对插入光标的几何位置
仍保留为人工全屏视觉检查项。

2026-09-04 又使用当时实际选中的搜狗拼音，在窗口与全屏模式分别通过原生逐键事件输入
`ni'hao`。两次预编辑期间，AX 输入值及结果值都保持为空；按空格后均提交为“你好”，
结果区同步显示“你好”。这次复验排除了直接文本注入绕过输入法的假阳性，但应用级截图
仍无法捕获输入法的独立候选窗口，因此候选面板相对插入光标的位置没有被标记为已完成。

同次验收实际开启 macOS VoiceOver：当时的 AX 树只暴露窗口、标题栏交通灯、窗口标题
和菜单，连续导航无法进入画布内容。2026-09-03 随后加入原生 AX 语义桥接：应用每次
组合后从实际 DSL 布局发布稳定的 `NSAccessibilityElement`，AX 聚焦和按下动作回到 EUI
已有的焦点与点击回调，不叠加透明原生控件。实测 AX 树已包含本地化的输入/搜索文本框、
按钮、下拉框和只读结果文本区；通过 AX 聚焦输入并键入 JSON 后，格式化结果值立即可读，
“压缩”按钮也能执行。文本变化只发送 value 通知，结构或尺寸变化才发送 layout 通知，
避免实时格式化时打断屏幕阅读器当前位置。仍需实际开启 VoiceOver 做最终连续导航复验。


### EUI 0.6.7 接入说明

升级前的 0.6.5 macOS 构建已实测数字与手动 JSON 操作切换、展开菜单时切换主题，以及
PNG 预览切回文本；这些路径未复现局部残影。输入控件回归测试覆盖组合态回车、
候选仅提交一次及普通回车换行。新版系统拼音的空格选词和候选窗相对光标位置
尚未完成端到端确认；上文的历史验证不替代本次复验。

- 结果文本和 CSV 使用 `onKeyEvent(KeyEvent)`，文本编辑保留独立的
  `TextInputEvent` 通道；Tab 导航、按键激活和焦点框使用框架实现。
- 快捷键、分页输入的选区/撤销回调、文件拖放、Windows IME、Data URL 图片和
  macOS AX 桥接通过 `cmake/patch_eui_*.cmake` 保留；补丁要求匹配固定版本，
  不匹配时配置直接失败。旧键盘导航补丁已移除。
- 每次状态驱动的 compose 完成后请求完整缓存重绘，主窗口与子窗口共用该策略；
  不是在空闲状态持续刷新。OpenGL 后备缓冲区仍采用保守同步。
- 首帧显示回调通过 `std::exchange` 清空后执行，避免部分标准库的
  `std::function` 移动后仍可调用而导致窗口反复显示/抢占焦点。
- `eui_neo_configure_app` 由新版负责添加入口源文件；禁用其默认图标与演示资源
  注入，继续使用 Zeus 自己的 Windows 资源和最小运行资源集。

## Windows 11 原生验证

2026-08-17 在 Windows 11 专业版 x64（build 26200）完成以下验证：

- MinGW-w64 UCRT 与 Visual Studio 2022/MSVC Debug 核心和 CLI 构建，两个
  工具链的 CTest 均为 4/4 通过；
- MinGW-w64 与 MSVC Release GUI/CLI、Windows 图标与 VersionInfo 资源以及
  CPack Portable ZIP 构建；
- ZIP SHA-256、许可文件、运行时资源和禁止资源检查；
- 解压目录中的完整 CLI 冒烟和 GUI 启动；
- GUI 中文、emoji、组合字符直输与渲染、JSON 自动识别/格式化及中文搜索；
- Windows IME 完整拼音预编辑、候选框定位与中文候选提交；
- 精确 10 MiB JSON、CSV 和应用处理服务基准。

MinGW GUI/CLI 采用静态运行时，`objdump` 已确认不再导入
`libgcc_s_seh-1.dll`、`libstdc++-6.dll` 或 `libwinpthread-1.dll`。2026-08-18
补充的真实按键验证确认 Windows 11 拼音组合 `zhong'wen` 能保持完整预编辑，候选
“中文”提交后不残留 ASCII 拼音。2026-08-18 又通过 GitHub CLI 下载并验证了线上
`v0.2.0` Windows Portable ZIP：发布附件 SHA-256
`9abc373bdd4d812cc1563b92433de112f50f405782f6562a2301ed9826633995` 匹配，包结构、
VersionInfo、CLI 冒烟和 GUI 启动均通过，GUI/CLI 均按该 Alpha 的发布策略保持未签名。
Windows 10 启动与 IME 仍保持待验收状态。

2026-08-27 补充完成 Windows 11 全量回归：MinGW-w64 Debug 核心测试 4/4、
Visual Studio 2022/MSVC Release 测试 5/5 通过；MSVC 使用 Visual Studio 生成器
构建 GUI、CLI、测试和 Portable ZIP，以避开中文系统上 Ninja `cmcldeps` 资源包装器
对本地化输出的不稳定处理。两个工具链的包均通过 SHA-256、内容、VersionInfo、CLI
和 GUI 启动校验，签名按当前策略不纳入本轮验收。

同次回归修正了合成 JSON/CSV 基准超过目标值几十字节的问题，三个基准现在都生成
精确 10,485,760 字节并验证边界。真实 GUI 验证覆盖中文、emoji、组合字符、JSON
格式化、搜索、Tab 可见焦点、普通输入撤销/重做；精确 10 MiB JSON 显示 640 页，
全选替换后可撤销恢复完整文档并重做；精确 10 MiB CSV 显示 640 页、173,715 行，
搜索得到 173,714 个数据单元格命中；10 MiB + 1 byte 输入会先显示保护提示，用户明确
继续后仍能完成处理且不崩溃。当前机器为 Windows 11，因此 Windows 10 真机启动、
字体和交互复验仍不能在本轮关闭。

## 依赖

- CMake 3.20+
- C++17 编译器
- Ninja（使用 presets 时）
- EUI-NEO v0.6.7（固定提交 `6daac649…`）
- pugixml v1.16（固定提交 `c8033ce9…`；MIT）
- PCRE2 10.50（固定提交 `0553d50c…`；静态 8 位库，关闭 JIT）
- yaml-cpp 0.9.0（固定提交 `56e3bb55…`；MIT）
- toml++ v3.5.1（固定提交 `efd80e03…`；MIT）
- macOS：Xcode Command Line Tools
- Windows：Visual Studio 2022 C++ Desktop Workload，或 WinLibs MinGW-w64 UCRT

在原生 Windows PowerShell 中使用 MinGW 动态链接的测试目标时，运行 `ctest`
前需确保对应的 `mingw64\bin` 已加入当前进程的 `PATH`；发布包中的 GUI/CLI
使用静态 MinGW 运行时，不需要这一环境配置。

## 构建核心

核心库不依赖 EUI，可离线构建与测试：

```sh
cmake --preset core
cmake --build --preset core
ctest --preset core
```

在 Clang/GCC 开发机上运行 AddressSanitizer 与 UndefinedBehaviorSanitizer：

```sh
cmake --preset core-sanitize
cmake --build --preset core-sanitize
ctest --preset core-sanitize
```

该预设面向 macOS/Linux 的 Clang/GCC，不构建桌面界面，覆盖核心处理、检测质量、
处理注册表和 CLI 冒烟测试；Windows 原生验证继续使用编译器严格警告与发布清单。

输出自动检测质量报告：

```sh
./build/core/zeus_detection_report
```

运行默认 10 MB 基准：

```sh
./build/core/zeus_core_benchmark
```

也可传入目标字节数：

```sh
./build/core/zeus_core_benchmark 1048576
```

CSV 10 MB 基准：

```sh
./build/core/zeus_csv_benchmark
```

应用实际处理服务的 10 MB JSON + CSV 管线基准：

```sh
./build/core/zeus_app_processing_benchmark
```

## 构建桌面应用

如果已经有 EUI-NEO v0.6.7 源码：

```sh
cmake --preset dev -DZEUS_EUI_NEO_SOURCE_DIR=/absolute/path/to/EUI-NEO
cmake --build --preset dev
./build/dev/zeus_tools
```

不传 `ZEUS_EUI_NEO_SOURCE_DIR` 时，CMake FetchContent 会下载并锁定到 v0.6.7 对应提交。pugixml、yaml-cpp 与 toml++ 分别锁定到 v1.16、0.9.0 和 v3.5.1。完成依赖下载后，业务核心和运行时处理均不需要网络。

## 目录

```text
include/zeus/       公共 C++ 核心接口
src/core/           格式检测、格式化、高亮文档和搜索
src/app/            应用状态、控制器、纯处理服务和 EUI-NEO 页面/控件
tests/              单元测试与性能基准
docs/               产品、架构、评估、实施和开发文档
resources/          应用图标与平台打包资源
scripts/            可重复执行的资源生成脚本
```

`tests/fixtures/` 中的 TSV 文件是可版本化的检测质量基线，不包含真实用户数据。
字段和转义规则见同目录 `README.md`。

`src/app/app.cpp` 只定义窗口和运行参数；`main_view.cpp` 只负责尺寸计算和页面编排；
`src/app/views/` 分别实现 Header、普通输入区、分页大输入编辑器、操作栏、Crypto、
结果区和搜索栏；分页状态与 UTF-8 边界算法位于 `large_input_paging.h`，视图交互位于
`large_input_editor.cpp`，避免普通输入面板承担大输入缓存与分页职责。
`app_controller.cpp` 负责状态变更、异步调度和用户操作；
`processing_service.cpp` 负责不依赖 EUI 的输入分析与单层解码。
自定义富文本和 CSV 控件不包含 EUI 的应用实现头，以避免多翻译单元重复定义。

更新 README 截图时，可通过 CMake 缓存参数 `ZEUS_DOCS_SCENARIO` 启动只使用
合成数据的固定场景：`json`、`csv`、`jwt`、`hmac`、`crc32`、`about`、`large-json`、
`large-csv` 或 `oversized`。后三项分别生成精确 10 MiB JSON、精确 10 MiB CSV 和
10 MiB + 1 byte 文本，仅用于性能/保护边界验收。该值未设置时，合成数据
不会编译进应用，也不会改变正常发行行为。

## 隐私约束

- 禁止把原始输入、格式化结果、搜索内容或未来的 HMAC 密钥写入日志。
- 设置文件目前只允许保存主题和语言偏好，不得扩展为输入历史或内容缓存。
- 基准只使用程序生成的合成数据。
- 发布构建不得增加网络、Shell 或任意文件访问能力，除非先更新架构决策和产品范围。
