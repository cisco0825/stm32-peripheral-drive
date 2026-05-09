# 贡献指南

感谢你对本项目的关注！以下是参与贡献的指南。

## 如何贡献

### 报告 Bug

1. 在 [Issues](https://github.com/your-username/stm32-peripheral-drive/issues) 页面创建新 Issue
2. 使用 Bug 报告模板，包含以下信息：
   - 芯片型号和开发板信息
   - 编译工具链版本
   - 问题描述和复现步骤
   - 期望行为 vs 实际行为
   - 相关代码片段或日志

### 提交功能请求

1. 在 Issues 页面创建新 Issue
2. 描述你希望添加的功能和使用场景
3. 如果可能，提供实现方案的思路

### 提交代码

1. Fork 本仓库
2. 创建功能分支: `git checkout -b feature/my-feature`
3. 编写代码并确保编译通过
4. 遵循代码规范 (见下方)
5. 提交更改: `git commit -m "feat: add my feature"`
6. 推送到远程: `git push origin feature/my-feature`
7. 创建 Pull Request

## 代码规范

### 命名规范

- **文件名**: 小写字母 + 下划线，如 `pwm_servo.c`
- **函数名**: 模块名_动词名词，如 `Servo_SetAngle()`
- **类型名**: 模块名_名词_t，如 `Servo_Channel_t`
- **宏定义**: 大写字母 + 下划线，如 `SERVO_MIN_PULSE_US`
- **全局变量**: g_ 前缀，如 `g_sys_tick_ms`

### 注释规范

- 所有公共 API 必须有 Doxygen 格式注释
- 使用 `@brief`, `@param`, `@return`, `@note` 标签
- 关键逻辑处添加行内注释
- 注释语言: 英文 (API 注释) + 中文 (实现细节)

示例:

```c
/**
 * @brief  设置舵机角度
 * @param  ch     舵机通道 (SERVO_CH1 或 SERVO_CH2)
 * @param  angle  目标角度 (0-180)
 * @return SERVO_OK 成功, SERVO_ERROR 参数越界
 */
Servo_Status_t Servo_SetAngle(Servo_Channel_t ch, uint16_t angle);
```

### 代码格式

- 使用 `.clang-format` 定义的格式化规则
- 缩进: 4 个空格
- 列宽限制: 100 字符
- 提交前运行 `make format` 格式化代码

### 提交信息规范

使用 [Conventional Commits](https://www.conventionalcommits.org/) 格式:

```
<type>(<scope>): <description>

[optional body]

[optional footer]
```

类型:
- `feat`: 新功能
- `fix`: 修复 Bug
- `docs`: 文档更新
- `style`: 代码格式调整 (不影响功能)
- `refactor`: 重构 (既不是新功能也不是修复)
- `perf`: 性能优化
- `test`: 测试相关
- `chore`: 构建/工具相关

示例:

```
feat(servo): add smooth movement support
fix(adc): correct filter overflow on channel switch
docs(readme): update hardware connection diagram
```

## 项目结构

添加新驱动模块时，请遵循以下结构:

```
inc/drivers/my_driver.h    # 头文件 (接口定义)
src/drivers/my_driver.c    # 源文件 (实现)
```

并在 `Makefile` 的 `C_SOURCES` 中添加源文件路径。

## 许可证

提交代码即表示你同意将代码以 MIT 许可证发布。