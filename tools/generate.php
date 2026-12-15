<?php

declare(strict_types=1);

/*
 * Writes the bindings of hailort.h: stubs/{types,constants,functions}.stub.php,
 * src/{types,constants,functions}.c, src/types.h, tools/since-5.5.txt, SUPPORT.md and bindings.json.
 * The C++ classes of the last two are read from stubs/{infer,genai}.stub.php, which are written by hand.
 *
 *   php84 tools/generate.php path/to/5.5.0/hailort.h path/to/5.3.0/hailort.h
 *
 * The first header is the one bound, the second the oldest one built against: a name only the
 * first declares is compiled under HAVE_HAILO_CLOCK_FREQUENCIES (config.m4).
 */

/* Written by hand in src/callbacks.c and stubs/callbacks.stub.php. */
const BY_HAND = ['hailo_set_notification_callback', 'hailo_remove_notification_callback',
    'hailo_stream_read_raw_buffer_async', 'hailo_stream_write_raw_buffer_async'];

/* Non-const struct pointers HailoRT reads. */
const INPUTS = ['hailo_create_pcie_device.device_info', 'hailo_create_vdevice.params', 'hailo_configure_vdevice.params',
    'hailo_configure_device.params', 'hailo_activate_network_group.activation_params',
    'hailo_demux_raw_frame_by_output_demuxer.raw_buffers', 'hailo_demux_by_name_raw_frame_by_output_demuxer.raw_buffers_by_name',
    'hailo_get_vstream_frame_size.vstream_info', 'hailo_get_vstream_frame_size.user_buffer_format',
    'hailo_infer.inputs_params', 'hailo_infer.input_buffers', 'hailo_infer.outputs_params', 'hailo_infer.output_buffers'];

/* Struct pointers HailoRT takes NULL for. */
const NULLABLE = ['hailo_create_vdevice.params', 'hailo_configure_vdevice.params', 'hailo_configure_device.params',
    'hailo_activate_network_group.activation_params', 'hailo_create_demuxer_by_stream.demux_params',
    'hailo_allocate_buffer.allocation_params'];

/* Lists whose count parameter is not the next one. */
const COUNTED_BY = ['hailo_infer.inputs_params' => 'inputs_count', 'hailo_infer.input_buffers' => 'inputs_count',
    'hailo_infer.outputs_params' => 'outputs_count', 'hailo_infer.output_buffers' => 'outputs_count',
    'hailo_get_supported_clock_frequencies.clocks_mhz' => 'count',
    'hailo_create_input_vstreams.input_vstreams' => 'inputs_count',
    'hailo_create_output_vstreams.output_vstreams' => 'outputs_count'];

/* Handles HailoRT dereferences without checking for NULL. */
const UNCHECKED = ['hailo_get_input_stream_frame_size.stream', 'hailo_get_output_stream_frame_size.stream',
    'hailo_get_physical_devices.vdevice', 'hailo_hef_make_input_vstream_params.hef', 'hailo_hef_make_output_vstream_params.hef'];

/* Functions that destroy their first argument. */
const RELEASES = ['hailo_release_device', 'hailo_release_vdevice', 'hailo_release_hef', 'hailo_deactivate_network_group',
    'hailo_release_input_transform_context', 'hailo_release_output_transform_context', 'hailo_release_output_demuxer',
    'hailo_release_input_vstreams', 'hailo_release_output_vstreams'];

/* Out handles whose life ends with the function's first argument. */
const OWNED = ['hailo_configure_vdevice', 'hailo_configure_device', 'hailo_get_physical_devices', 'hailo_activate_network_group',
    'hailo_get_input_stream', 'hailo_get_output_stream', 'hailo_create_input_vstreams', 'hailo_create_output_vstreams'];

/* C arrays of structs, and the field that says how many elements are set. */
const STRUCT_COUNTS = ['hailo_configure_network_group_params_t.stream_params_by_name' => 'stream_params_by_name_count',
    'hailo_configure_network_group_params_t.network_params_by_name' => 'network_params_by_name_count',
    'hailo_configure_params_t.network_group_params' => 'network_group_params_count',
    'hailo_pix_buffer_t.planes' => 'number_of_planes', 'hailo_detections_t.detections' => 'count',
    'hailo_vdevice_params_t.device_ids' => 'device_count'];

/* Members of a C union: the expression that says the member is the one set. */
const UNION_MEMBERS = [
    'hailo_stream_info_t.shape' => '!php_hailo_is_nms(%s->format.order)',
    'hailo_stream_info_t.hw_shape' => '!php_hailo_is_nms(%s->format.order)',
    'hailo_stream_info_t.nms_info' => 'php_hailo_is_nms(%s->format.order)',
    'hailo_vstream_info_t.shape' => '!php_hailo_is_nms(%s->format.order)',
    'hailo_vstream_info_t.nms_shape' => 'php_hailo_is_nms(%s->format.order)',
];

/* hailo_notification_t.body, by id. */
const NOTIFICATION_BODY = [
    'HAILO_NOTIFICATION_ID_ETHERNET_RX_ERROR' => 'rx_error_notification',
    'HAILO_NOTIFICATION_ID_HEALTH_MONITOR_TEMPERATURE_ALARM' => 'health_monitor_temperature_alarm_notification',
    'HAILO_NOTIFICATION_ID_HEALTH_MONITOR_DATAFLOW_SHUTDOWN' => 'health_monitor_dataflow_shutdown_notification',
    'HAILO_NOTIFICATION_ID_HEALTH_MONITOR_OVERCURRENT_ALARM' => 'health_monitor_overcurrent_alert_notification',
    'HAILO_NOTIFICATION_ID_LCU_ECC_CORRECTABLE_ERROR' => 'health_monitor_lcu_ecc_error_notification',
    'HAILO_NOTIFICATION_ID_LCU_ECC_UNCORRECTABLE_ERROR' => 'health_monitor_lcu_ecc_error_notification',
    'HAILO_NOTIFICATION_ID_CPU_ECC_ERROR' => 'health_monitor_cpu_ecc_notification',
    'HAILO_NOTIFICATION_ID_CPU_ECC_FATAL' => 'health_monitor_cpu_ecc_notification',
    'HAILO_NOTIFICATION_ID_DEBUG' => 'debug_notification',
    'HAILO_NOTIFICATION_ID_CONTEXT_SWITCH_BREAKPOINT_REACHED' => 'context_switch_breakpoint_reached_notification',
    'HAILO_NOTIFICATION_ID_HEALTH_MONITOR_CLOCK_CHANGED_EVENT' => 'health_monitor_clock_changed_notification',
    'HAILO_NOTIFICATION_ID_HW_INFER_MANAGER_INFER_DONE' => 'hw_infer_manager_infer_done_notification',
    'HAILO_NOTIFICATION_ID_CONTEXT_SWITCH_RUN_TIME_ERROR_EVENT' => 'context_switch_run_time_error',
    'HAILO_NOTIFICATION_ID_THROTTLING_STATE_CHANGE_EVENT' => 'throttling_state_change',
];
const BODY_UNION = 'hailo_notification_message_parameters_t';

/* Macros that are not a value. */
const NOT_VALUES = ['_HAILORT_H_', 'INVALID_QUANT_INFO', 'HAILO_STATUS_VARIABLES', 'HAILO_STATUS__X',
    'HAILO_DEFAULT_TRANSFORM_PARAMS', 'HAILO_PCIE_STREAM_PARAMS_DEFAULT', 'HAILO_ACTIVATE_NETWORK_GROUP_PARAMS_DEFAULT'];

/*
 * Every throw in src/, by the id in its binding: comment. A refusal has a probe that shows the crash
 * it prevents; a translate is HailoRT's own answer; a marshal is a PHP value of the wrong type.
 */
const SITES = [
    'hailo-released-handle' => ['refusal', 'tests/Probes/ReleasedHandleTest.php'],
    'hailo-list-count' => ['refusal', 'tests/Probes/CountTest.php'],
    'hailo-struct-count' => ['refusal', 'tests/Probes/CountTest.php'],
    'hailort-no-native' => ['refusal', 'tests/Probes/NoNativeTest.php'],
    'hailort-error' => ['translate'],
    'hailo-handle-type' => ['marshal'],
    'hailo-struct-type' => ['marshal'],
    'hailort-list-type' => ['marshal'],
    'hailort-object-or-array' => ['marshal'],
    'hailort-hef-type' => ['marshal'],
    'hailort-buffers-type' => ['marshal'],
    'hailort-bindings-type' => ['marshal'],
    'hailort-frames-type' => ['marshal'],
    'hailort-videos-type' => ['marshal'],
];

const GATE = 'HAVE_HAILO_CLOCK_FREQUENCIES';
const NOTE = 'Generated by tools/generate.php from hailort.h. Do not edit; rerun the tool.';

function stop(string $message): never
{
    fwrite(STDERR, $message . "\n");
    exit(1);
}

/** @return array{functions: array, handles: list<string>, enums: list<string>, structs: array, constants: array} */
function parse_header(string $path): array
{
    $raw = @file_get_contents($path);
    if ($raw === false) {
        stop("cannot read {$path}");
    }
    $s = preg_replace(['#/\*.*?\*/#s', '#//[^\n]*#'], '', $raw);
    $functions = $structs = $enums = $constants = [];

    preg_match_all('/HAILORTAPI\s+([\w ]+?[\s*]+)(hailo_\w+)\s*\(([^;]*?)\)\s*(?:DEPRECATED\([^)]*\))?\s*;/s', $s, $m, PREG_SET_ORDER);
    foreach ($m as [, $result, $name, $params]) {
        $list = [];
        foreach (array_map('trim', explode(',', preg_replace('/\s+/', ' ', $params))) as $p) {
            preg_match('/^(const )?(\w+) ?(\**) ?(\w+)$/', $p, $q) || stop("cannot parse {$name}: {$p}");
            $list[] = ['const' => $q[1] !== '', 'type' => $q[2], 'stars' => strlen($q[3]), 'name' => $q[4]];
        }
        $functions[$name] = ['result' => preg_replace('/\s+/', ' ', trim($result)), 'params' => $list];
    }

    preg_match_all('/typedef struct \w+ \*(hailo_\w+);/', $s, $m);
    $handles = $m[1];

    preg_match_all('/typedef (struct|union|enum)\s*\w*\s*\{/', $s, $m, PREG_OFFSET_CAPTURE | PREG_SET_ORDER);
    foreach ($m as $hit) {
        $start = $at = $hit[0][1] + strlen($hit[0][0]);
        for ($depth = 1; $depth > 0; $at++) {
            $depth += match ($s[$at]) { '{' => 1, '}' => -1, default => 0 };
        }
        $body = substr($s, $start, $at - $start - 1);
        preg_match('/\G\s*(\w+)/', $s, $q, 0, $at);
        if ($hit[1][0] === 'enum') {
            $enums[] = $q[1];
            foreach (array_filter(array_map('trim', explode(',', $body))) as $entry) {
                if (preg_match('/^(HAILO_\w+)\s*(=|$)/', $entry, $e)) {
                    $constants[$q[1]][$e[1]] = 'int';
                }
            }
            continue;
        }
        $fields = [];
        /* Unions and unnamed structs are flattened: C reads their members by the same name. */
        $flat = preg_replace(['/\b(?:struct|union)\s*\{/', '/\}\s*;/', '/DEPRECATED\("[^"]*"\)/', '/EMPTY_STRUCT_PLACEHOLDER/'], '', $body);
        foreach (array_filter(array_map('trim', explode(';', $flat))) as $f) {
            preg_match('/^(const )?(\w+)\s*(\**)\s*(\w+)(?:\[(\w+)\])?$/', preg_replace('/\s+/', ' ', $f), $g) || stop("cannot parse {$q[1]}: {$f}");
            $fields[$g[4]] = ['type' => $g[2], 'stars' => strlen($g[3]), 'size' => $g[5] ?? null];
        }
        $structs[$q[1]] = $fields;
    }

    preg_match_all('/HAILO_STATUS__X\(\d+,\s*(HAILO_\w+)/', $s, $m);
    $constants['hailo_status'] = array_fill_keys($m[1], 'int') + ($constants['hailo_status'] ?? []);
    $enums[] = 'hailo_status';
    preg_match_all('/^#define[ \t]+(\w+)(\([^)]*\))?[ \t]*(.*)$/m', $s, $m, PREG_SET_ORDER);
    foreach ($m as [$line, $name, , $value]) {
        if (in_array($name, NOT_VALUES, true) || $value === '' && ! str_contains($line, '(')) {
            continue;
        }
        $text = $value . $line;
        $constants['#define'][$name] = str_contains($text, '"') || str_ends_with($name, '_GROUP_ID') ? 'string'
            : (preg_match('/\d\.\d*f?\b/', $text) ? 'float' : 'int');
    }

    return compact('functions', 'handles', 'enums', 'structs', 'constants');
}

[$new, $old] = [$argv[1] ?? '', $argv[2] ?? ''];
if ($new === '' || $old === '') {
    stop('usage: php tools/generate.php path/to/5.5.0/hailort.h path/to/5.3.0/hailort.h');
}
$h = parse_header($new);
$before = parse_header($old);
$union = $h['structs'][BODY_UNION];
unset($h['structs'][BODY_UNION]);
$h['structs']['hailo_stream_parameters_t'] = array_slice($h['structs']['hailo_stream_parameters_t'], 0, 3, true);

/** int, float, bool, or null when $type is none of them. */
function scalar(string $type): ?string
{
    global $h;

    return match (true) {
        in_array($type, ['float32_t', 'float64_t', 'double', 'float'], true) => 'float',
        $type === 'bool' => 'bool',
        preg_match('/^(u?int\d+_t|size_t|int|unsigned)$/', $type) === 1, in_array($type, $h['enums'], true) => 'int',
        default => null,
    };
}

/** The shape of a struct field: [kind, php type, default]. */
function field_shape(string $struct, string $name, array $f): array
{
    global $h;
    $isStruct = isset($h['structs'][$f['type']]);

    return match (true) {
        $f['type'] === BODY_UNION => ['body', '?object', 'null'],
        $f['type'] === 'char' && $f['stars'] === 1 => ['cstring', '?string', 'null'],
        $isStruct && $f['stars'] === 1 => ['pointers', '?array', 'null'],
        $f['stars'] > 0 => ['address', 'int', '0'],
        $f['type'] === 'char' => ['chars', 'string', "''"],
        $f['type'] === 'uint8_t' && $f['size'] !== null => ['bytes', 'string', "''"],
        $isStruct && $f['size'] !== null => ['structs', 'array', '[]'],
        $isStruct => ['struct', $f['type'], null],
        scalar($f['type']) !== null && $f['size'] === null => [scalar($f['type']), scalar($f['type']), ['int' => '0', 'float' => '0.0', 'bool' => 'false'][scalar($f['type'])]],
        default => stop("no shape for {$struct}.{$name}"),
    };
}

/* Every struct HailoRT reads, with what it holds: these get a reader. */
$read = [];
$mark = function (string $type) use (&$mark, &$read, $h): void {
    if (! isset($h['structs'][$type]) || isset($read[$type])) {
        return;
    }
    $read[$type] = true;
    foreach ($h['structs'][$type] as $f) {
        $mark($f['type']);
    }
};
foreach ($h['functions'] as $fn => $def) {
    foreach ($def['params'] as $p) {
        if ($p['const'] || $p['stars'] === 0 || in_array("{$fn}.{$p['name']}", INPUTS, true)) {
            $mark($p['type']);
        }
    }
}

/* ---- types ---- */

$stub = "<?php\n\n/** @generate-class-entries */\n\n/* " . NOTE . " Implementations: src/types.c. */\n";
$head = "/* " . NOTE . " */\n#ifndef HAILO_TYPES_H\n#define HAILO_TYPES_H\n\n#include \"runtime.h\"\n\n"
    . "/* An order whose frames are detections: the NMS member of an info struct's union is the one set. */\nbool php_hailo_is_nms(hailo_format_order_t order);\n\n";
$c = "/* " . NOTE . " */\n#include \"types.h\"\n#include \"../stubs/types_arginfo.h\"\n\n"
    . "/* HailoRT deprecates fields it still fills. */\n#pragma GCC diagnostic ignored \"-Wdeprecated-declarations\"\n\n";
$entries = $methods = $setup = '';

foreach ($h['handles'] as $class) {
    $stub .= "\n/** @not-serializable */\nfinal class {$class}\n{\n    private function __construct() {}\n\n"
        . "    /** The native address; 0 once HailoRT destroyed the object. */\n    public function pointer(): int {}\n\n"
        . "    /** The object at a native address; null for 0. */\n    public static function fromPointer(int \$pointer): ?static {}\n}\n";
    $head .= "extern zend_class_entry *php_hailo_ce_{$class};\n";
    $entries .= "zend_class_entry *php_hailo_ce_{$class};\n";
    $methods .= "HAILO_POINTER_METHODS({$class})\n";
    $setup .= "\tphp_hailo_ce_{$class} = register_class_{$class}();\n\tphp_hailo_handle_setup(php_hailo_ce_{$class});\n";
}

$protos = $bodies = '';
foreach ($h['structs'] as $class => $fields) {
    $props = '';
    $to = $from = $init = $late = '';
    $slot = 0;
    foreach ($fields as $name => $f) {
        [$kind, $php, $default] = field_shape($class, $name, $f);
        $props .= "    public {$php} \${$name}" . ($default === null ? '' : " = {$default}") . ";\n\n";
        $type = $f['type'];
        $ce = "php_hailo_ce_{$type}";
        $count = STRUCT_COUNTS["{$class}.{$name}"] ?? null;
        $size = $f['size'];
        $write = match ($kind) {
            'int' => "ZVAL_LONG(HAILO_SLOT(obj, {$slot}), (zend_long) in->{$name});",
            'float' => "ZVAL_DOUBLE(HAILO_SLOT(obj, {$slot}), (double) in->{$name});",
            'bool' => "ZVAL_BOOL(HAILO_SLOT(obj, {$slot}), in->{$name});",
            'address' => "ZVAL_LONG(HAILO_SLOT(obj, {$slot}), (zend_long) (uintptr_t) in->{$name});",
            'chars' => "ZVAL_STRINGL(HAILO_SLOT(obj, {$slot}), in->{$name}, strnlen(in->{$name}, sizeof(in->{$name})));",
            'bytes' => "ZVAL_STRINGL(HAILO_SLOT(obj, {$slot}), (const char *) in->{$name}, sizeof(in->{$name}));",
            'cstring' => "if (in->{$name} != NULL) {\n\t\tZVAL_STRING(HAILO_SLOT(obj, {$slot}), in->{$name});\n\t}",
            'struct' => "php_hailo_{$type}_to(&in->{$name}, HAILO_SLOT(obj, {$slot}));",
            'structs', 'pointers' => ($kind === 'pointers' ? "if (in->{$name} != NULL) " : '') . "{\n\t\tzval list, element;\n\t\tsize_t n = "
                . ($count === null ? $size : ($size === '0' || $kind === 'pointers' ? "in->{$count}" : "MIN((size_t) in->{$count}, (size_t) {$size})"))
                . ";\n\t\tarray_init_size(&list, (uint32_t) n);\n\t\tfor (size_t i = 0; i < n; i++) {\n\t\t\tphp_hailo_{$type}_to(&in->{$name}[i], &element);\n"
                . "\t\t\tadd_next_index_zval(&list, &element);\n\t\t}\n\t\tZVAL_COPY_VALUE(HAILO_SLOT(obj, {$slot}), &list);\n\t}",
            'body' => "switch (in->id) {\n" . implode('', array_map(
                static fn (string $id, string $member): string => "\t\tcase {$id}: php_hailo_{$union[$member]['type']}_to(&in->body.{$member}, HAILO_SLOT(obj, {$slot})); break;\n",
                array_keys(NOTIFICATION_BODY), NOTIFICATION_BODY)) . "\t\tdefault: break;\n\t}",
        };
        $guard = UNION_MEMBERS["{$class}.{$name}"] ?? null;
        if ($guard !== null) {
            $to .= "\tif (" . sprintf($guard, 'in') . ") {\n\t\t{$write}\n\t} else {\n\t\tphp_hailo_{$type}_to(&(const {$type}) {0}, HAILO_SLOT(obj, {$slot}));\n\t}\n";
        } else {
            $to .= "\t{$write}\n";
        }
        if ($kind === 'struct') {
            $init .= "\tif (Z_ISUNDEF_P(HAILO_SLOT(Z_OBJ_P(ZEND_THIS), {$slot}))) {\n\t\tphp_hailo_{$type}_to(&(const {$type}) {0}, HAILO_SLOT(Z_OBJ_P(ZEND_THIS), {$slot}));\n\t}\n";
        }
        if (isset($read[$class])) {
            $reader = match ($kind) {
                'int' => "out->{$name} = ({$type}) php_hailo_prop_long(obj, {$slot});",
                'float' => "out->{$name} = ({$type}) php_hailo_prop_double(obj, {$slot});",
                'bool' => "out->{$name} = php_hailo_prop_bool(obj, {$slot});",
                'address' => "out->{$name} = (void *) (uintptr_t) php_hailo_prop_long(obj, {$slot});",
                'chars' => "php_hailo_prop_chars(obj, {$slot}, out->{$name}, sizeof(out->{$name}));",
                'bytes' => "php_hailo_prop_bytes(obj, {$slot}, out->{$name}, sizeof(out->{$name}));",
                'cstring' => "out->{$name} = Z_TYPE_P(php_hailo_prop(obj, {$slot})) == IS_STRING ? Z_STRVAL_P(php_hailo_prop(obj, {$slot})) : NULL;",
                'struct' => "if (Z_TYPE_P(php_hailo_prop(obj, {$slot})) == IS_OBJECT && !php_hailo_{$type}_from(Z_OBJ_P(php_hailo_prop(obj, {$slot})), &out->{$name})) {\n\t\treturn false;\n\t}",
                'structs' => "if (!php_hailo_struct_count(php_hailo_prop_long(obj, " . array_search($count, array_keys($fields), true) . "), {$size}, \"{$class}::\${$count}\")\n"
                    . "\t\t|| !php_hailo_{$type}_list(php_hailo_prop(obj, {$slot}), out->{$name}, {$size}, \"{$class}::\${$name}\")) {\n\t\treturn false;\n\t}",
                'pointers' => "if (Z_TYPE_P(php_hailo_prop(obj, {$slot})) == IS_ARRAY) {\n\t\tsize_t n = zend_hash_num_elements(Z_ARRVAL_P(php_hailo_prop(obj, {$slot})));\n"
                    . "\t\tif (!php_hailo_struct_count(php_hailo_prop_long(obj, " . array_search($count, array_keys($fields), true) . "), n, \"{$class}::\${$count}\")) {\n\t\t\treturn false;\n\t\t}\n"
                    . "\t\tout->{$name} = ecalloc(n + 1, sizeof({$type})); /* freed by the function that read the struct */\n"
                    . "\t\tif (!php_hailo_{$type}_list(php_hailo_prop(obj, {$slot}), out->{$name}, n, \"{$class}::\${$name}\")) {\n\t\t\treturn false;\n\t\t}\n\t}",
                'body' => stop("{$class} is never read"),
            };
            /* A plane is a user pointer or a file descriptor: the descriptor counts when the pointer is 0. */
            if ($class === 'hailo_pix_buffer_plane_t' && $name === 'fd') {
                $reader = "if (out->user_ptr == NULL) {\n\t\tout->fd = (int) php_hailo_prop_long(obj, {$slot});\n\t}";
            }
            if ($guard !== null) {
                $late .= "\tif (" . sprintf($guard, 'out') . ") {\n\t\t{$reader}\n\t}\n";
            } else {
                $from .= "\t{$reader}\n";
            }
        }
        $slot++;
    }
    $ctor = $init === '' ? '' : "    public function __construct() {}\n\n";
    $stub .= "\n/** {$class}, zeroed as C's {0}. */\nfinal class {$class}\n{\n{$props}{$ctor}"
        . "    /** A copy of the {$class} at an address; null for 0. */\n    public static function fromPointer(int \$pointer): ?{$class} {}\n}\n";
    $head .= "extern zend_class_entry *php_hailo_ce_{$class};\nvoid php_hailo_{$class}_to(const {$class} *in, zval *rv);\n";
    $entries .= "zend_class_entry *php_hailo_ce_{$class};\n";
    $setup .= "\tphp_hailo_ce_{$class} = register_class_{$class}();\n";
    $bodies .= "\nvoid php_hailo_{$class}_to(const {$class} *in, zval *rv)\n{\n\tzend_object *obj;\n\n\tobject_init_ex(rv, php_hailo_ce_{$class});\n\tobj = Z_OBJ_P(rv);\n"
        . ($fields === [] ? "\t(void) in;\n\t(void) obj;\n" : $to) . "}\n";
    $methods .= "\nZEND_METHOD({$class}, fromPointer)\n{\n\tzend_long pointer;\n\n\tZEND_PARSE_PARAMETERS_START(1, 1)\n\t\tZ_PARAM_LONG(pointer)\n\tZEND_PARSE_PARAMETERS_END();\n"
        . "\tif (pointer != 0) {\n\t\tphp_hailo_{$class}_to((const {$class} *) (uintptr_t) pointer, return_value);\n\t}\n}\n";
    if ($init !== '') {
        $methods .= "\nZEND_METHOD({$class}, __construct)\n{\n\tZEND_PARSE_PARAMETERS_NONE();\n{$init}}\n";
    }
    if (isset($read[$class])) {
        $head .= "bool php_hailo_{$class}_from(zend_object *obj, {$class} *out);\nbool php_hailo_{$class}_list(zval *list, {$class} *out, size_t capacity, const char *what);\n";
        $bodies .= "\nbool php_hailo_{$class}_from(zend_object *obj, {$class} *out)\n{\n" . ($fields === [] ? "\t(void) obj;\n\tmemset(out, 0, sizeof(*out));\n" : $from . $late) . "\treturn true;\n}\n"
            . "\nbool php_hailo_{$class}_list(zval *list, {$class} *out, size_t capacity, const char *what)\n{\n\tzval *element;\n\tsize_t i = 0;\n\n"
            . "\tif (Z_TYPE_P(list) != IS_ARRAY) {\n\t\treturn true;\n\t}\n\tZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(list), element) {\n\t\tif (i == capacity) {\n\t\t\tbreak;\n\t\t}\n\t\tZVAL_DEREF(element);\n"
            . "\t\tif (Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != php_hailo_ce_{$class}) {\n\t\t\tzend_type_error(\"%s must hold only {$class}, %s given\", what, zend_zval_value_name(element)); /* binding:hailo-struct-type */\n\t\t\treturn false;\n\t\t}\n"
            . "\t\tif (!php_hailo_{$class}_from(Z_OBJ_P(element), &out[i++])) {\n\t\t\treturn false;\n\t\t}\n\t} ZEND_HASH_FOREACH_END();\n\treturn true;\n}\n";
    }
}
/* HailoRTCommon::is_nms(): the deprecated HAILO_FORMAT_ORDER_HAILO_NMS is not one. */
$nms = array_filter(array_keys($h['constants']['hailo_format_order_t']), static fn (string $n): bool => str_contains($n, '_NMS_'));
$bodies = "\nbool php_hailo_is_nms(hailo_format_order_t order)\n{\n\tswitch (order) {\n" . implode('', array_map(static fn (string $n): string => "\t\tcase {$n}:\n", $nms))
    . "\t\t\treturn true;\n\t\tdefault:\n\t\t\treturn false;\n\t}\n}\n" . $bodies;

$root = dirname(__DIR__);
@mkdir("{$root}/stubs");
file_put_contents("{$root}/stubs/types.stub.php", $stub);
file_put_contents("{$root}/src/types.h", $head . "\n#endif\n");
file_put_contents("{$root}/src/types.c", $c . $entries . $bodies . "\n" . $methods . "\nvoid php_hailo_register_types(void)\n{\n{$setup}}\n");

/* ---- constants ---- */

$stub = "<?php\n\n/** @generate-class-entries */\n\n/* " . NOTE . " */\n";
$since = [];
$total = 0;
foreach ($h['constants'] as $group => $names) {
    $stub .= "\n/* {$group} */\n";
    foreach ($names as $name => $type) {
        $total++;
        $gated = ! isset($before['constants'][$group][$name]);
        $entry = "\n/**\n * @var {$type}\n * @cvalue {$name}\n */\nconst {$name} = UNKNOWN;\n";
        $stub .= $gated ? "\n#ifdef " . GATE . "{$entry}#endif\n" : $entry;
        if ($gated) {
            $since[] = $name;
        }
    }
}
file_put_contents("{$root}/stubs/constants.stub.php", $stub);
file_put_contents("{$root}/src/constants.c", "/* " . NOTE . " */\n#include \"runtime.h\"\n#include \"../stubs/constants_arginfo.h\"\n\nvoid php_hailo_register_constants(int module_number)\n{\n\tregister_constants_symbols(module_number);\n}\n");

/* ---- functions ---- */

$stub = "<?php\n\n/** @generate-class-entries */\n\n/* " . NOTE . " Implementations: src/functions.c. */\n";
$c = "/* " . NOTE . " */\n#include \"types.h\"\n#include \"../stubs/functions_arginfo.h\"\n\n/* HailoRT deprecates functions it still exports. */\n#pragma GCC diagnostic ignored \"-Wdeprecated-declarations\"\n";
$generated = 0;
foreach ($h['functions'] as $fn => ['result' => $result, 'params' => $params]) {
    if (! isset($before['functions'][$fn])) {
        $since[] = $fn;
    }
    if (in_array($fn, BY_HAND, true)) {
        continue;
    }
    $generated++;
    $sig = $decl = $zpp = $call = [];
    $pre = $post = $free = '';
    $index = array_flip(array_column($params, 'name'));
    foreach ($params as $i => $p) {
        ['const' => $const, 'type' => $t, 'stars' => $stars, 'name' => $n] = $p;
        $no = $i + 1;
        $key = "{$fn}.{$n}";
        $next = $params[$i + 1] ?? null;
        $isHandle = in_array($t, $h['handles'], true);
        $isStruct = isset($h['structs'][$t]);
        $ce = "php_hailo_ce_{$t}";
        $input = $const || in_array($key, INPUTS, true);
        $sized = static fn (?array $q): bool => $q !== null && in_array($q['type'], ['size_t', 'uint32_t'], true) && preg_match('/(count|length|number_of_\w+)$/', $q['name']) === 1;
        $countName = COUNTED_BY[$key] ?? (($isHandle || $isStruct) && $stars === 1 && $sized($next) ? $next['name'] : null);
        $owner = in_array($fn, OWNED, true) ? $params[0]['name'] : 'NULL';

        if ($stars === 0 && $isHandle) {
            $sig[] = "{$t} \${$n}";
            $decl[] = "zval *z_{$n};";
            $zpp[] = "Z_PARAM_OBJECT_OF_CLASS(z_{$n}, {$ce})";
            $decl[] = "{$t} {$n};";
            if (in_array($key, UNCHECKED, true)) {
                $pre .= "\t{$n} = php_hailo_handle_arg(z_{$n}, {$no});\n\tif (EG(exception)) {\n\t\tRETURN_THROWS();\n\t}\n";
            } else {
                $pre .= "\t{$n} = HAILO_PTR(z_{$n});\n";
            }
            $call[] = $n;
        } elseif ($stars === 0 && $isStruct) {
            $sig[] = "{$t} \${$n}";
            $decl[] = "zval *z_{$n};";
            $decl[] = "{$t} {$n} = {0};";
            $zpp[] = "Z_PARAM_OBJECT_OF_CLASS(z_{$n}, {$ce})";
            $pre .= "\tif (!php_hailo_{$t}_from(Z_OBJ_P(z_{$n}), &{$n})) {\n\t\tgoto done;\n\t}\n";
            $call[] = $n;
        } elseif ($stars === 0) {
            $php = scalar($t) ?? stop("no shape for {$key}");
            $sig[] = "{$php} \${$n}";
            $decl[] = ['int' => 'zend_long', 'float' => 'double', 'bool' => 'bool'][$php] . " {$n};";
            $zpp[] = ['int' => 'Z_PARAM_LONG', 'float' => 'Z_PARAM_DOUBLE', 'bool' => 'Z_PARAM_BOOL'][$php] . "({$n})";
            $call[] = "({$t}) {$n}";
        } elseif ($t === 'char') {
            $sig[] = "?string \${$n}";
            $decl[] = "zend_string *{$n} = NULL;";
            $zpp[] = "Z_PARAM_" . ($n === 'file_name' ? 'PATH_STR' : 'STR') . "_OR_NULL({$n})";
            $call[] = "{$n} != NULL ? ZSTR_VAL({$n}) : NULL";
        } elseif ($stars === 1 && in_array($t, ['void', 'uint8_t', 'hailo_scan_devices_params_t'], true)) {
            $sig[] = "int \${$n}";
            $decl[] = "zend_long {$n};";
            $zpp[] = "Z_PARAM_LONG({$n})";
            $call[] = '(' . ($const ? 'const ' : '') . "{$t} *) (uintptr_t) {$n}";
        } elseif ($input && $countName !== null) {
            $sig[] = "array \${$n}";
            $decl[] = "HashTable *z_{$n};";
            $zpp[] = "Z_PARAM_ARRAY_HT(z_{$n})";
            $cno = $index[$countName] + 1;
            $pre .= "\tif (!php_hailo_list_count({$countName}, zend_hash_num_elements(z_{$n}), {$cno}, {$no})) {\n\t\tgoto done;\n\t}\n";
            if ($isHandle) {
                $decl[] = "void **{$n} = NULL;";
                $pre .= "\t{$n} = php_hailo_handles_from(z_{$n}, {$countName}, {$ce}, {$no});\n\tif ({$n} == NULL) {\n\t\tgoto done;\n\t}\n";
                $call[] = "({$t} *) {$n}";
            } else {
                $decl[] = "{$t} *{$n} = NULL;";
                $pre .= "\t{$n} = ecalloc((size_t) zend_hash_num_elements(z_{$n}) + 1, sizeof({$t}));\n\t{\n\t\tzval list;\n\t\tZVAL_ARR(&list, z_{$n});\n"
                    . "\t\tif (!php_hailo_{$t}_list(&list, {$n}, (size_t) zend_hash_num_elements(z_{$n}), \"\${$n}\")) {\n\t\t\tgoto done;\n\t\t}\n\t}\n";
                $call[] = $n;
            }
            $free .= "\tif ({$n} != NULL) {\n\t\tefree({$n});\n\t}\n";
        } elseif ($input && $isStruct) {
            $null = in_array($key, NULLABLE, true);
            $sig[] = ($null ? '?' : '') . "{$t} \${$n}";
            $decl[] = "zval *z_{$n} = NULL;";
            $decl[] = "{$t} *{$n} = NULL;";
            $zpp[] = 'Z_PARAM_OBJECT_OF_CLASS' . ($null ? '_OR_NULL' : '') . "(z_{$n}, {$ce})";
            $pre .= "\tif (z_{$n} != NULL) {\n\t\t{$n} = ecalloc(1, sizeof({$t}));\n\t\tif (!php_hailo_{$t}_from(Z_OBJ_P(z_{$n}), {$n})) {\n\t\t\tgoto done;\n\t\t}\n\t}\n";
            $free .= "\tif ({$n} != NULL) {\n" . ($t === 'hailo_vdevice_params_t' ? "\t\tif ({$n}->device_ids != NULL) {\n\t\t\tefree({$n}->device_ids);\n\t\t}\n" : '') . "\t\tefree({$n});\n\t}\n";
            $call[] = $n;
        } elseif ($countName !== null) {
            /* A C array HailoRT fills, at most as long as its count parameter says. */
            $by = $params[$index[$countName]];
            $room = $by['stars'] === 1 ? "c_{$countName}" : "{$countName} > 0 ? (size_t) {$countName} : 0";
            $filled = $by['stars'] === 1 ? "c_{$countName}" : "room_{$n}";
            foreach ($params as $q) {
                if ($by['stars'] === 0 && $q['stars'] === 1 && str_starts_with($q['name'], 'number_of_')) {
                    $filled = "c_{$q['name']}";
                }
            }
            $sig[] = "?array &\${$n}";
            array_push($decl, "zval *z_{$n};", "{$t} *{$n} = NULL;", "size_t room_{$n} = 0;");
            $zpp[] = "Z_PARAM_ZVAL(z_{$n})";
            $pre .= "@@ROOM@@\troom_{$n} = {$room};\n\t{$n} = ecalloc(room_{$n} + 1, sizeof({$t}));\n";
            $post .= "\t{\n\t\tzval list, element;\n\t\tarray_init(&list);\n\t\tfor (size_t i = 0; ret == HAILO_SUCCESS && i < MIN(room_{$n}, (size_t) {$filled}); i++) {\n"
                . "\t\t\t" . ($isHandle ? "php_hailo_box(&element, {$n}[i], {$owner}, {$ce});" : ($isStruct ? "php_hailo_{$t}_to(&{$n}[i], &element);" : "ZVAL_LONG(&element, (zend_long) {$n}[i]);"))
                . "\n\t\t\tadd_next_index_zval(&list, &element);\n\t\t}\n\t\tZEND_TRY_ASSIGN_REF_TMP(z_{$n}, &list);\n\t}\n";
            $free .= "\tif ({$n} != NULL) {\n\t\tefree({$n});\n\t}\n";
            $call[] = $n;
        } elseif ($isHandle || $isStruct) {
            $sig[] = "?{$t} &\${$n}";
            $decl[] = "zval *z_{$n};";
            $zpp[] = "Z_PARAM_ZVAL(z_{$n})";
            if ($isHandle) {
                $decl[] = "{$t} {$n} = NULL;";
                $call[] = "&{$n}";
                $make = "php_hailo_box(&value, {$n}, {$owner}, {$ce});";
            } else {
                $decl[] = "{$t} *{$n} = NULL;";
                $pre .= "\t{$n} = ecalloc(1, sizeof({$t}));\n";
                $free .= "\tif ({$n} != NULL) {\n\t\tefree({$n});\n\t}\n";
                $call[] = $n;
                $make = "php_hailo_{$t}_to({$n}, &value);";
            }
            $post .= "\t{\n\t\tzval value;\n\t\tZVAL_NULL(&value);\n\t\tif (ret == HAILO_SUCCESS) {\n\t\t\t{$make}\n\t\t}\n\t\tZEND_TRY_ASSIGN_REF_TMP(z_{$n}, &value);\n\t}\n";
        } elseif ($t === 'void') {
            $sig[] = "?int &\${$n}";
            array_push($decl, "zval *z_{$n};", "void *c_{$n} = NULL;");
            $zpp[] = "Z_PARAM_ZVAL(z_{$n})";
            $call[] = "&c_{$n}";
            $post .= "\tZEND_TRY_ASSIGN_REF_LONG(z_{$n}, (zend_long) (uintptr_t) c_{$n});\n";
        } else {
            /* A scalar HailoRT fills; a count is read too. */
            $php = scalar($t) ?? stop("no shape for {$key}");
            $sig[] = "?{$php} &\${$n}";
            array_push($decl, "zval *z_{$n};", "{$t} c_{$n} = 0;");
            $zpp[] = "Z_PARAM_ZVAL(z_{$n})";
            $counts = array_filter($params, static fn (array $q, int $j): bool => (COUNTED_BY["{$fn}.{$q['name']}"] ?? null) === $n
                || $j === $i - 1 && $q['stars'] === 1 && ! $q['const'] && isset($index[$n]) && $sized($p) && $t !== 'bool', ARRAY_FILTER_USE_BOTH);
            if ($counts !== []) {
                $read_count = "\t{\n\t\tzval *given = z_{$n};\n\t\tZVAL_DEREF(given);\n\t\tif (Z_TYPE_P(given) == IS_LONG && Z_LVAL_P(given) > 0) {\n\t\t\tc_{$n} = ({$t}) Z_LVAL_P(given);\n\t\t}\n\t}\n";
                $pre = str_contains($pre, '@@ROOM@@') ? str_replace('@@ROOM@@', $read_count, $pre) : $pre . $read_count;
            }
            $call[] = "&c_{$n}";
            $post .= "\t" . ['int' => "ZEND_TRY_ASSIGN_REF_LONG(z_{$n}, (zend_long) c_{$n});", 'float' => "ZEND_TRY_ASSIGN_REF_DOUBLE(z_{$n}, (double) c_{$n});", 'bool' => "ZEND_TRY_ASSIGN_REF_BOOL(z_{$n}, c_{$n});"][$php] . "\n";
        }
    }
    $pre = str_replace('@@ROOM@@', '', $pre);
    if (in_array($fn, RELEASES, true)) {
        $first = $params[0]['name'];
        $post = isset($params[1])
            ? "\tfor (zend_long i = 0; ret == HAILO_SUCCESS && i < {$params[1]['name']}; i++) {\n\t\tphp_hailo_release({$first}[i]);\n\t}\n"
            : "\tif (ret == HAILO_SUCCESS) {\n\t\tphp_hailo_release({$first});\n\t}\n";
    }
    $php = ['hailo_status' => 'int', 'size_t' => 'int', 'const char*' => '?string'][$result] ?? stop("{$fn}: {$result}");
    $cresult = ['hailo_status' => 'hailo_status ret = HAILO_UNINITIALIZED', 'size_t' => 'size_t ret = 0', 'const char*' => 'const char *ret = NULL'][$result];
    $return = $result === 'const char*' ? "\tif (ret != NULL) {\n\t\tRETURN_STRING(ret);\n\t}\n" : "\tRETURN_LONG((zend_long) ret);\n";
    $gate = ! isset($before['functions'][$fn]);
    $count = count($params);
    $stub .= "\n" . ($gate ? '#ifdef ' . GATE . "\n" : '') . "function {$fn}(" . implode(', ', $sig) . "): {$php} {}\n" . ($gate ? "#endif\n" : '');
    $usesDone = str_contains($pre, 'goto done');
    $c .= "\n" . ($gate ? '#ifdef ' . GATE . "\n" : '') . "PHP_FUNCTION({$fn})\n{\n\t{$cresult};\n\t" . implode("\n\t", $decl)
        . "\n\n\tZEND_PARSE_PARAMETERS_START({$count}, {$count})\n\t\t" . implode("\n\t\t", $zpp) . "\n\tZEND_PARSE_PARAMETERS_END();\n\n{$pre}"
        . "\tret = {$fn}(" . implode(', ', $call) . ");\n{$post}"
        . ($usesDone ? "\ndone:\n" : '') . $free . ($usesDone ? "\tif (EG(exception)) {\n\t\tRETURN_THROWS();\n\t}\n" : '') . $return . "}\n" . ($gate ? "#endif\n" : '');
}
$c .= "\nvoid php_hailo_register_functions(void)\n{\n\tzend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);\n}\n";
file_put_contents("{$root}/stubs/functions.stub.php", $stub);
file_put_contents("{$root}/src/functions.c", $c);
file_put_contents("{$root}/tools/since-5.5.txt", implode("\n", $since) . "\n");

/* ---- SUPPORT.md and bindings.json ---- */

$classes = [];
foreach (['infer', 'genai'] as $file) {
    $namespace = $class = '';
    $gated = false;
    foreach (file("{$root}/stubs/{$file}.stub.php") as $line) {
        if (preg_match('/^namespace (\S+) \{/', $line, $m)) {
            $namespace = $m[1];
        } elseif (preg_match('/^(?:final )?class (\w+)/', $line, $m)) {
            $class = "{$namespace}\\{$m[1]}";
            $classes[$class] = [];
        } elseif (str_starts_with($line, '#ifdef') || str_starts_with($line, '#endif')) {
            $gated = str_starts_with($line, '#ifdef');
        } elseif (preg_match('/^    public (?:static )?function (\w+)/', $line, $m)) {
            $classes[$class][$m[1]] = $gated;
        }
    }
}
$methods = array_sum(array_map('count', $classes));
$newer = ' — HailoRT 5.5.0 or newer';
$md = "# HailoRT API support\n\nHailoRT 5.5.0, 5.3.0 or newer — " . count($h['functions']) . " C functions and {$methods} C++ methods bound — " . date('Y-m-d') . "\n\n"
    . "Generated by `php tools/generate.php`. One line per function or method. One marked 5.5.0 is absent when the extension is built against an older HailoRT.\n\n"
    . '## hailort.h (' . count($h['functions']) . ")\n\n";
foreach (array_keys($h['functions']) as $fn) {
    $md .= "- [x] `{$fn}`" . (isset($before['functions'][$fn]) ? '' : $newer) . "\n";
}
foreach ($classes as $class => $names) {
    $md .= "\n## {$class} (" . count($names) . ")\n\n";
    foreach ($names as $name => $gated) {
        $md .= "- [x] `{$name}`" . ($gated ? $newer : '') . "\n";
    }
    $md .= $names === [] ? "Properties only.\n" : '';
}
file_put_contents("{$root}/SUPPORT.md", $md);
file_put_contents("{$root}/bindings.json", json_encode([
    'symbols' => array_keys($h['functions']),
    'classes' => [...$h['handles'], ...array_keys($h['structs']), ...array_keys($classes)],
    'sites' => array_map(static fn (array $s): array => $s[0] === 'refusal' ? ['kind' => $s[0], 'outcome' => 1, 'probe' => $s[1]] : ['kind' => $s[0]], SITES),
], JSON_PRETTY_PRINT | JSON_UNESCAPED_SLASHES) . "\n");

printf("%d functions (%d by hand),%d handles, %d structs, %d constants, %d only in the newer header\n",
    count($h['functions']), count(BY_HAND), count($h['handles']), count($h['structs']), $total, count($since));
